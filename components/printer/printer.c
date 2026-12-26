#include "printer.h"

#include <errno.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <string.h>

#include "esp_check.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "nvs_flash.h"
#include "ticket.h"
#include "wifi_secrets.h"

#define SEND_LIMIT_US (15 * 1000000LL)  // For connecting and sending together.
#define ATTEMPT_LIMIT_US (2 * 1000000LL)
#define ATTEMPT_PAUSE_MS 500  // The printer refused up to 3 attempts in experiment 0004.

_Static_assert(sizeof(BLITZER_WIFI_PASSWORD) > 8, "the Wi-Fi password is too short");

static const char *TAG = "printer";

static void (*report_change)(bool connected);
static _Atomic uint32_t address;  // 0 while the printer is not connected.

static void on_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_AP_STADISCONNECTED) {
        address = 0;
        ESP_LOGW(TAG, "printer left");
        report_change(false);
    } else if (base == IP_EVENT && id == IP_EVENT_AP_STAIPASSIGNED) {
        // The printer is the only device that knows the password.
        const ip_event_ap_staipassigned_t *event = data;
        address = event->ip.addr;
        ESP_LOGI(TAG, "printer connected");
        report_change(true);
    }
}

static esp_err_t init_storage(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_RETURN_ON_ERROR(nvs_flash_erase(), TAG, "erase settings");
        err = nvs_flash_init();
    }
    return err;
}

esp_err_t printer_start(void (*on_change)(bool connected))
{
    report_change = on_change;
    ESP_RETURN_ON_ERROR(init_storage(), TAG, "settings");
    ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "network");
    ESP_RETURN_ON_ERROR(esp_event_loop_create_default(), TAG, "events");
    ESP_RETURN_ON_FALSE(esp_netif_create_default_wifi_ap(), ESP_FAIL, TAG, "interface");
    const wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&init), TAG, "Wi-Fi");
    ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), TAG, "storage");
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(WIFI_EVENT, WIFI_EVENT_AP_STADISCONNECTED, on_event, NULL),
        TAG, "Wi-Fi events");
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(IP_EVENT, IP_EVENT_AP_STAIPASSIGNED, on_event, NULL), TAG,
        "address events");
    wifi_config_t config = {
        .ap =
            {
                .ssid = BLITZER_WIFI_NAME,
                .password = BLITZER_WIFI_PASSWORD,
                .channel = 1,
                .authmode = WIFI_AUTH_WPA2_PSK,
                .max_connection = 1,
            },
    };
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_AP), TAG, "mode");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_AP, &config), TAG, "config");
    return esp_wifi_start();
}

// Waits until the socket can be written to, but not longer than `until`.
static bool wait_writable(int s, int64_t until)
{
    const int64_t left = until - esp_timer_get_time();
    if (left <= 0) {
        errno = ETIMEDOUT;
        return false;
    }
    fd_set sockets;
    FD_ZERO(&sockets);
    FD_SET(s, &sockets);
    struct timeval wait = {.tv_sec = left / 1000000, .tv_usec = left % 1000000};
    const int ready = select(s + 1, NULL, &sockets, NULL, &wait);
    if (ready == 0) {
        errno = ETIMEDOUT;
    }
    return ready > 0;
}

// One attempt. A blocking connect() could take longer than the whole limit.
static bool try_connect(int s, uint32_t ip, int64_t until)
{
    const struct sockaddr_in target = {
        .sin_family = AF_INET,
        .sin_port = htons(CONFIG_BLITZER_PRINTER_PORT),
        .sin_addr.s_addr = ip,
    };
    if (fcntl(s, F_SETFL, O_NONBLOCK) < 0) {
        return false;
    }
    if (connect(s, (const struct sockaddr *)&target, sizeof(target)) == 0) {
        return true;
    }
    if (errno != EINPROGRESS || !wait_writable(s, until)) {
        return false;
    }
    int error = 0;
    socklen_t size = sizeof(error);
    if (getsockopt(s, SOL_SOCKET, SO_ERROR, &error, &size) < 0) {
        return false;
    }
    errno = error;
    return error == 0;
}

static int connect_printer(int64_t deadline)
{
    for (int attempt = 1; esp_timer_get_time() < deadline; attempt++) {
        const uint32_t ip = address;
        if (ip == 0) {
            ESP_LOGE(TAG, "the printer left before the ticket was sent");
            return -1;
        }
        const int s = socket(AF_INET, SOCK_STREAM, 0);
        if (s < 0) {
            ESP_LOGE(TAG, "no socket: %s", strerror(errno));
            return -1;
        }
        const int64_t limit = esp_timer_get_time() + ATTEMPT_LIMIT_US;
        if (try_connect(s, ip, limit < deadline ? limit : deadline)) {
            return s;
        }
        ESP_LOGW(TAG, "attempt %d failed: %s", attempt, strerror(errno));
        close(s);
        vTaskDelay(pdMS_TO_TICKS(ATTEMPT_PAUSE_MS));
    }
    return -1;
}

// Collects the short rows of a ticket, so that they travel in full packets.
typedef struct {
    int s;
    int64_t deadline;
    size_t used;
    char data[1400];
} sender_t;

static bool flush(sender_t *sender)
{
    size_t done = 0;
    while (done < sender->used) {
        if (!wait_writable(sender->s, sender->deadline)) {
            return false;
        }
        const int sent = send(sender->s, sender->data + done, sender->used - done, 0);
        if (sent < 0 && errno != EAGAIN && errno != EWOULDBLOCK) {
            return false;
        }
        done += sent > 0 ? (size_t)sent : 0;
    }
    sender->used = 0;
    return true;
}

static bool add(void *context, const char *data, size_t length)
{
    sender_t *sender = context;
    if (sender->used + length > sizeof(sender->data) && !flush(sender)) {
        return false;
    }
    memcpy(sender->data + sender->used, data, length);
    sender->used += length;
    return true;
}

esp_err_t printer_send(const uint8_t *dots)
{
    static sender_t sender;  // Too large for the stack; only one ticket is sent at a time.
    const int64_t deadline = esp_timer_get_time() + SEND_LIMIT_US;
    const int s = connect_printer(deadline);
    if (s < 0) {
        return ESP_ERR_TIMEOUT;
    }
    sender = (sender_t){.s = s, .deadline = deadline};
    const bool ok = ticket_write_zpl(dots, add, &sender) && flush(&sender);
    if (!ok) {
        ESP_LOGE(TAG, "sending failed: %s", strerror(errno));
    }
    shutdown(s, SHUT_WR);
    close(s);
    return ok ? ESP_OK : ESP_FAIL;
}
