// Experiment 0004: print a test ticket on the ZQ610 over Wi-Fi.
// tools/read_board.py resets the board and shows the log.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "driver/gpio.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_check.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "nvs_flash.h"
#include "wifi_secrets.h"

static const char *TAG = "experiment";

#define PIN_FLASH GPIO_NUM_12  // Held low, so the flash unit stays off.

// 1: the ESP32 provides the network and the printer joins it.
// 0: the ESP32 and the printer both join the mobile hotspot.
#define ACCESS_POINT 1

#define ACCESS_POINT_CHANNEL 1
#define PRINTER_JOIN_TIMEOUT_MS 200000  // Includes a restart of the printer.
#define PRINTER_PORT 9100
#define WIFI_TIMEOUT_MS 40000
#define PRINTER_ATTEMPTS 10

#define WIDTH 384  // Dots, 48 mm at 203 dpi.
#define IMAGE_HEIGHT 128

#define GOT_IP BIT0
static EventGroupHandle_t events;
static volatile bool joining;
static volatile uint32_t printer_address;

static void on_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED && joining) {
        // 201 = network not found, 15 or 204 = usually a wrong password.
        const wifi_event_sta_disconnected_t *event = data;
        printf("WIFI disconnected, reason %d\n", event->reason);
        xEventGroupClearBits(events, GOT_IP);
        vTaskDelay(pdMS_TO_TICKS(500));
        esp_wifi_connect();
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        printer_address = inet_addr(PRINTER_IP);
        xEventGroupSetBits(events, GOT_IP);
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_AP_STACONNECTED) {
        printf("AP device joined at %lld ms\n", esp_timer_get_time() / 1000);
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_AP_STADISCONNECTED) {
        const wifi_event_ap_stadisconnected_t *event = data;
        printf("AP device left at %lld ms, reason %d\n", esp_timer_get_time() / 1000,
               event->reason);
        xEventGroupClearBits(events, GOT_IP);
    } else if (base == IP_EVENT && id == IP_EVENT_AP_STAIPASSIGNED) {
        // The printer is the only device that knows the password.
        const ip_event_ap_staipassigned_t *event = data;
        printer_address = event->ip.addr;
        printf("AP address " IPSTR " assigned at %lld ms\n", IP2STR(&event->ip),
               esp_timer_get_time() / 1000);
        xEventGroupSetBits(events, GOT_IP);
    }
}

// Shows whether the antenna receives anything and whether the hotspot offers 2.4 GHz.
// Prints no names, because the log would otherwise list the neighbours' networks.
static esp_err_t scan(void)
{
    ESP_RETURN_ON_ERROR(esp_wifi_scan_start(NULL, true), TAG, "start scan");
    static wifi_ap_record_t found[30];
    uint16_t count = 30;
    ESP_RETURN_ON_ERROR(esp_wifi_scan_get_ap_records(&count, found), TAG, "read scan");
    int ours = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp((const char *)found[i].ssid, WIFI_NAME) == 0) {
            ours++;
            printf("SCAN hotspot: channel %d, signal %d dBm, security %d\n",
                   found[i].primary, found[i].rssi, (int)found[i].authmode);
        }
    }
    // The list is sorted by signal strength.
    printf("SCAN %d networks on 2.4 GHz, strongest %d dBm, hotspot %s\n", count,
           count ? found[0].rssi : 0, ours ? "found" : "NOT found");
    return ESP_OK;
}

static esp_err_t init_wifi(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_RETURN_ON_ERROR(nvs_flash_erase(), TAG, "erase settings");
        err = nvs_flash_init();
    }
    ESP_RETURN_ON_ERROR(err, TAG, "settings");
    ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "network");
    ESP_RETURN_ON_ERROR(esp_event_loop_create_default(), TAG, "events");
    if (ACCESS_POINT) {
        esp_netif_create_default_wifi_ap();
    } else {
        esp_netif_create_default_wifi_sta();
    }
    events = xEventGroupCreate();

    const wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&init), TAG, "Wi-Fi");
    ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), TAG, "storage");
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_event, NULL), TAG, "");
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(IP_EVENT, ESP_EVENT_ANY_ID, on_event, NULL), TAG, "");
    return ESP_OK;
}

static esp_err_t start_access_point(void)
{
    wifi_config_t config = {
        .ap = {
            .ssid = BLITZER_WIFI_NAME,
            .password = BLITZER_WIFI_PASSWORD,
            .channel = ACCESS_POINT_CHANNEL,
            .authmode = WIFI_AUTH_WPA2_PSK,
            .max_connection = 1,
        },
    };
    ESP_RETURN_ON_ERROR(init_wifi(), TAG, "init");
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_AP), TAG, "mode");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_AP, &config), TAG, "config");
    ESP_RETURN_ON_ERROR(esp_wifi_start(), TAG, "start");
    printf("AP started at %lld ms, waiting for the printer\n", esp_timer_get_time() / 1000);
    const EventBits_t bits = xEventGroupWaitBits(events, GOT_IP, pdFALSE, pdTRUE,
                                                 pdMS_TO_TICKS(PRINTER_JOIN_TIMEOUT_MS));
    return bits & GOT_IP ? ESP_OK : ESP_ERR_TIMEOUT;
}

static esp_err_t join_wifi(void)
{
    const int64_t start = esp_timer_get_time();
    ESP_RETURN_ON_ERROR(init_wifi(), TAG, "init");
    wifi_config_t config = {
        .sta = {
            .ssid = WIFI_NAME,
            .password = WIFI_PASSWORD,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
            .sae_pwe_h2e = WPA3_SAE_PWE_BOTH,
        },
    };
    ESP_RETURN_ON_ERROR(esp_wifi_set_mode(WIFI_MODE_STA), TAG, "mode");
    ESP_RETURN_ON_ERROR(esp_wifi_set_config(WIFI_IF_STA, &config), TAG, "config");
    ESP_RETURN_ON_ERROR(esp_wifi_start(), TAG, "start");

    ESP_RETURN_ON_ERROR(scan(), TAG, "scan");
    joining = true;
    esp_wifi_connect();
    const EventBits_t bits = xEventGroupWaitBits(events, GOT_IP, pdFALSE, pdTRUE,
                                                 pdMS_TO_TICKS(WIFI_TIMEOUT_MS));
    if (!(bits & GOT_IP)) {
        return ESP_ERR_TIMEOUT;
    }
    wifi_ap_record_t ap;
    ESP_RETURN_ON_ERROR(esp_wifi_sta_get_ap_info(&ap), TAG, "signal");
    printf("WIFI connected after %lld ms, channel %d, signal %d dBm\n",
           (esp_timer_get_time() - start) / 1000, ap.primary, ap.rssi);
    return ESP_OK;
}

// The printer can take a moment to answer when its Wi-Fi saves power.
static int connect_printer(void)
{
    const struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(PRINTER_PORT),
        .sin_addr.s_addr = printer_address,
    };
    const struct timeval timeout = {.tv_sec = 5};
    const int64_t start = esp_timer_get_time();
    for (int attempt = 1; attempt <= PRINTER_ATTEMPTS; attempt++) {
        const int s = socket(AF_INET, SOCK_STREAM, 0);
        if (s < 0) {
            return -1;
        }
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        if (connect(s, (const struct sockaddr *)&address, sizeof(address)) == 0) {
            printf("PRINTER connected on attempt %d after %lld ms\n", attempt,
                   (esp_timer_get_time() - start) / 1000);
            return s;
        }
        printf("PRINTER attempt %d failed: %s\n", attempt, strerror(errno));
        close(s);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    return -1;
}

static bool send_all(int s, const char *data, size_t length)
{
    while (length > 0) {
        const int sent = send(s, data, length, 0);
        if (sent <= 0) {
            printf("PRINTER send failed: %s\n", strerror(errno));
            return false;
        }
        data += sent;
        length -= sent;
    }
    return true;
}

static bool query(const char *name)
{
    const int s = connect_printer();
    if (s < 0) {
        return false;
    }
    char text[200];
    snprintf(text, sizeof(text), "! U1 getvar \"%s\"\r\n", name);
    int length = 0;
    if (send_all(s, text, strlen(text))) {
        // The answer is one quoted string and may arrive in parts.
        int quotes = 0;
        while (quotes < 2 && length < sizeof(text) - 1) {
            const int n = recv(s, text + length, sizeof(text) - 1 - length, 0);
            if (n <= 0) {
                break;
            }
            for (int i = length; i < length + n; i++) {
                quotes += text[i] == '"';
                if (text[i] == '\r' || text[i] == '\n') {
                    text[i] = ' ';
                }
            }
            length += n;
        }
    }
    close(s);
    text[length] = '\0';
    printf("PRINTER %s = %s\n", name, length ? text : "no answer");
    return length > 0;
}

// White to black from left to right with a 2-dot frame. 8 x 8 ordered dithering gives 64
// steps, so the fade has no visible bands of its own.
static bool send_gradient(int s)
{
    char text[WIDTH / 4 + 1];
    const int size = WIDTH / 8 * IMAGE_HEIGHT;
    snprintf(text, sizeof(text), "^GFA,%d,%d,%d,", size, size, WIDTH / 8);
    if (!send_all(s, text, strlen(text))) {
        return false;
    }
    for (int y = 0; y < IMAGE_HEIGHT; y++) {
        for (int digit = 0; digit < WIDTH / 4; digit++) {
            int value = 0;
            for (int x = digit * 4; x < digit * 4 + 4; x++) {
                int threshold = 0;
                for (int bit = 0; bit < 3; bit++) {
                    const int xb = x >> bit & 1;
                    const int yb = y >> bit & 1;
                    threshold = threshold << 2 | (xb ^ yb) << 1 | yb;
                }
                const bool frame =
                    x < 2 || x >= WIDTH - 2 || y < 2 || y >= IMAGE_HEIGHT - 2;
                value = value << 1 | (frame || x * 65 / WIDTH > threshold);
            }
            text[digit] = "0123456789ABCDEF"[value];
        }
        if (!send_all(s, text, WIDTH / 4)) {
            return false;
        }
    }
    return true;
}

static esp_err_t print_ticket(void)
{
    static const char before[] =
        "^XA^CI28^PW384^LL560^LH0,0"
        "^FO0,80^A0N,48,48^FDBlitzer ESP32^FS"
        "^FO0,140^A0N,28,28^FDÄÖÜ äöü ß 87 km/h CHF 120.–^FS"
        "^FO0,185";
    static const char after[] =
        "^FS^FO0,330^A0N,24,24^FDGedruckt ohne Handy und PC^FS"
        "^FO0,370^GB384,4,4^FS^PQ1^XZ";
    const int s = connect_printer();
    if (s < 0) {
        return ESP_FAIL;
    }
    const int64_t start = esp_timer_get_time();
    const bool ok = send_all(s, before, strlen(before)) && send_gradient(s) &&
                    send_all(s, after, strlen(after));
    shutdown(s, SHUT_WR);
    close(s);
    printf("TICKET %s after %lld ms\n", ok ? "sent" : "NOT sent",
           (esp_timer_get_time() - start) / 1000);
    return ok ? ESP_OK : ESP_FAIL;
}

static esp_err_t run(void)
{
    // Low before the pin becomes an output, so the flash cannot light up here.
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_FLASH, 0), TAG, "flash level");
    const gpio_config_t flash = {
        .pin_bit_mask = 1ULL << PIN_FLASH,
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&flash), TAG, "flash pin");

    // Print only after a reset by read_board.py, not each time the board gets power. The
    // pause lets that reset cancel the run that starts right after loading the firmware.
    const esp_reset_reason_t reason = esp_reset_reason();
    vTaskDelay(pdMS_TO_TICKS(5000));
    printf("RESET reason=%d\n", (int)reason);
    if (reason != ESP_RST_USB) {
        printf("Not printing: run tools/read_board.py\n");
        return ESP_ERR_INVALID_STATE;
    }

    ESP_RETURN_ON_ERROR(ACCESS_POINT ? start_access_point() : join_wifi(), TAG, "Wi-Fi");
    if (!query("device.host_status") || !query("odometer.total_print_length")) {
        return ESP_FAIL;
    }
    ESP_RETURN_ON_ERROR(print_ticket(), TAG, "print");
    vTaskDelay(pdMS_TO_TICKS(6000));
    return query("device.host_status") && query("odometer.total_print_length") ? ESP_OK
                                                                                : ESP_FAIL;
}

void app_main(void)
{
    // With the driver installed, output waits for the PC instead of being dropped.
    usb_serial_jtag_driver_config_t usb_config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_config));
    usb_serial_jtag_vfs_use_driver();

    const esp_err_t err = run();
    printf("\nDONE %s\n", esp_err_to_name(err));
}
