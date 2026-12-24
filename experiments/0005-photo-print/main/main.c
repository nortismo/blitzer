// Experiment 0005: press the button, take a photo and print it on the ZQ610.
// Runs without a PC. With tools/read_board.py, the first print is also sent over USB.

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/gpio.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_camera.h"
#include "esp_check.h"
#include "esp_event.h"
#include "esp_heap_caps.h"
#include "esp_netif.h"
#include "esp_rom_crc.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "mbedtls/base64.h"
#include "nvs_flash.h"
#include "wifi_secrets.h"

static const char *TAG = "experiment";

#define PIN_FLASH GPIO_NUM_12          // Held low, so the flash unit stays off.
#define PIN_READY GPIO_NUM_21          // LED on the board: on when a press will print.
#define PIN_BUTTON GPIO_NUM_14         // Arcade button, pressed = low.
#define PIN_BUTTON_ONBOARD GPIO_NUM_47
#define DEBOUNCE_MS 20

#define PRINTER_PORT 9100
#define PRINTER_ATTEMPTS 10

#define WIDTH 384  // Dots, 48 mm at 203 dpi. Same shape as the photo, 4:3.
#define HEIGHT 288
#define UPSIDE_DOWN 0  // 1 turns the photo by 180 degrees, for a camera mounted upside down.

static volatile uint32_t printer_address;  // 0 while the printer is not connected.

// Pins and settings as tested in experiment 0001.
static const camera_config_t CAMERA = {
    .pin_pwdn = -1,
    .pin_reset = -1,
    .pin_xclk = 45,
    .pin_sccb_sda = 1,
    .pin_sccb_scl = 2,
    .pin_d0 = 39,
    .pin_d1 = 40,
    .pin_d2 = 41,
    .pin_d3 = 4,
    .pin_d4 = 7,
    .pin_d5 = 8,
    .pin_d6 = 46,
    .pin_d7 = 48,
    .pin_vsync = 6,
    .pin_href = 42,
    .pin_pclk = 5,
    .xclk_freq_hz = 20000000,
    .ledc_timer = LEDC_TIMER_0,
    .ledc_channel = LEDC_CHANNEL_0,
    .pixel_format = PIXFORMAT_RGB565,
    .frame_size = FRAMESIZE_SVGA,
    .fb_count = 1,
    .fb_location = CAMERA_FB_IN_PSRAM,
    .grab_mode = CAMERA_GRAB_WHEN_EMPTY,
};

static void on_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_AP_STADISCONNECTED) {
        printer_address = 0;
        printf("PRINTER left\n");
    } else if (base == IP_EVENT && id == IP_EVENT_AP_STAIPASSIGNED) {
        const ip_event_ap_staipassigned_t *event = data;
        printer_address = event->ip.addr;
        printf("PRINTER joined after %lld ms\n", esp_timer_get_time() / 1000);
    }
}

static esp_err_t start_access_point(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_RETURN_ON_ERROR(nvs_flash_erase(), TAG, "erase settings");
        err = nvs_flash_init();
    }
    ESP_RETURN_ON_ERROR(err, TAG, "settings");
    ESP_RETURN_ON_ERROR(esp_netif_init(), TAG, "network");
    ESP_RETURN_ON_ERROR(esp_event_loop_create_default(), TAG, "events");
    esp_netif_create_default_wifi_ap();
    const wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    ESP_RETURN_ON_ERROR(esp_wifi_init(&init), TAG, "Wi-Fi");
    ESP_RETURN_ON_ERROR(esp_wifi_set_storage(WIFI_STORAGE_RAM), TAG, "storage");
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_event, NULL), TAG, "");
    ESP_RETURN_ON_ERROR(
        esp_event_handler_register(IP_EVENT, ESP_EVENT_ANY_ID, on_event, NULL), TAG, "");
    wifi_config_t config = {
        .ap = {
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

static int connect_printer(void)
{
    const struct timeval timeout = {.tv_sec = 5};
    for (int attempt = 1; attempt <= PRINTER_ATTEMPTS && printer_address; attempt++) {
        const struct sockaddr_in address = {
            .sin_family = AF_INET,
            .sin_port = htons(PRINTER_PORT),
            .sin_addr.s_addr = printer_address,
        };
        const int s = socket(AF_INET, SOCK_STREAM, 0);
        if (s < 0) {
            return -1;
        }
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        if (connect(s, (const struct sockaddr *)&address, sizeof(address)) == 0) {
            return s;
        }
        printf("PRINTER attempt %d failed: %s\n", attempt, strerror(errno));
        close(s);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    return -1;
}

// Shrinks the photo to the print size and converts it to brightness, by averaging.
static void shrink(const camera_fb_t *fb, uint8_t *gray)
{
    for (int y = 0; y < HEIGHT; y++) {
        const int y0 = y * fb->height / HEIGHT, y1 = (y + 1) * fb->height / HEIGHT;
        for (int x = 0; x < WIDTH; x++) {
            const int x0 = x * fb->width / WIDTH, x1 = (x + 1) * fb->width / WIDTH;
            int sum = 0;
            for (int v = y0; v < y1; v++) {
                const uint8_t *p = fb->buf + (v * fb->width + x0) * 2;
                for (int u = x0; u < x1; u++, p += 2) {
                    const int r = p[0] & 0xF8;
                    const int g = (p[0] & 0x07) << 5 | (p[1] & 0xE0) >> 3;
                    const int b = (p[1] & 0x1F) << 3;
                    sum += (r * 77 + g * 150 + b * 29) >> 8;
                }
            }
            const int i = y * WIDTH + x;
            gray[UPSIDE_DOWN ? WIDTH * HEIGHT - 1 - i : i] = sum / ((y1 - y0) * (x1 - x0));
        }
    }
}

// Uses the full range from black to white, leaving out the darkest and brightest 1 %, and
// brightens the middle, because printed dots run together and look darker.
static void improve_contrast(uint8_t *gray)
{
    int count[256] = {0};
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        count[gray[i]]++;
    }
    const int cut = WIDTH * HEIGHT / 100;
    int low = 0, high = 255;
    for (int sum = count[0]; sum < cut && low < 254; sum += count[++low]) {
    }
    for (int sum = count[255]; sum < cut && high > low + 1; sum += count[--high]) {
    }
    printf("PHOTO brightness %d to %d of 255\n", low, high);
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int v = (gray[i] - low) * 255 / (high - low);
        v = v < 0 ? 0 : v > 255 ? 255 : v;
        gray[i] = v + v * (255 - v) / 510;
    }
}

// Floyd-Steinberg: every dot becomes black or white, the error goes to its neighbours.
static void dither(uint8_t *gray)
{
    static int16_t row[2][WIDTH + 2];
    memset(row, 0, sizeof(row));
    for (int y = 0; y < HEIGHT; y++) {
        int16_t *now = row[y & 1] + 1, *next = row[~y & 1] + 1;
        memset(next - 1, 0, sizeof(row[0]));
        for (int x = 0; x < WIDTH; x++) {
            const int wanted = gray[y * WIDTH + x] + now[x] / 16;
            const int dot = wanted < 128 ? 0 : 255;
            const int error = wanted - dot;
            gray[y * WIDTH + x] = dot;
            now[x + 1] += error * 7;
            next[x - 1] += error * 3;
            next[x] += error * 5;
            next[x + 1] += error;
        }
    }
}

static bool send_ticket(int s, const uint8_t *dots, int number)
{
    char text[400];
    const int size = WIDTH / 8 * HEIGHT;
    snprintf(text, sizeof(text),
             "^XA^CI28^PW%d^LL640^LH0,0"
             "^FO0,80^FB%d,1,0,C^A0N,52,52^FDERWISCHT!^FS"
             "^FO0,145^GFA,%d,%d,%d,",
             WIDTH, WIDTH, size, size, WIDTH / 8);
    if (!send_all(s, text, strlen(text))) {
        return false;
    }
    for (int y = 0; y < HEIGHT; y++) {
        char line[WIDTH / 4];
        for (int digit = 0; digit < WIDTH / 4; digit++) {
            int value = 0;
            for (int bit = 0; bit < 4; bit++) {
                value = value << 1 | (dots[y * WIDTH + digit * 4 + bit] == 0);
            }
            line[digit] = "0123456789ABCDEF"[value];
        }
        if (!send_all(s, line, sizeof(line))) {
            return false;
        }
    }
    snprintf(text, sizeof(text),
             "^FS^FO0,450^FB%d,1,0,C^A0N,28,28^FDBitte lächeln! Foto Nr. %d^FS"
             "^FO0,495^GB%d,4,4^FS^PQ1^XZ", WIDTH, number, WIDTH);
    return send_all(s, text, strlen(text));
}

// Same format as in experiment 0001, see tools/read_board.py.
static void send_preview(uint8_t *dots)
{
    uint8_t *jpg = NULL;
    size_t len = 0;
    if (!fmt2jpg(dots, WIDTH * HEIGHT, WIDTH, HEIGHT, PIXFORMAT_GRAYSCALE, 90, &jpg, &len)) {
        printf("PREVIEW failed\n");
        return;
    }
    printf("\nIMG_BEGIN print %d %d %u %08lx\n", WIDTH, HEIGHT, (unsigned)len,
           (unsigned long)esp_rom_crc32_le(0, jpg, len));
    for (size_t pos = 0; pos < len; pos += 90) {
        unsigned char line[128];
        size_t written;
        const size_t chunk = len - pos < 90 ? len - pos : 90;
        mbedtls_base64_encode(line, sizeof(line), &written, jpg + pos, chunk);
        printf("D:%s\n", line);
    }
    printf("IMG_END print\n");
    free(jpg);
}

static esp_err_t photograph_and_print(uint8_t *gray, int number)
{
    const int64_t start = esp_timer_get_time();
    // The first frame may be older than the press, and the second one may have begun
    // before it.
    for (int i = 0; i < 2; i++) {
        camera_fb_t *old = esp_camera_fb_get();
        if (old) {
            esp_camera_fb_return(old);
        }
    }
    camera_fb_t *fb = esp_camera_fb_get();
    ESP_RETURN_ON_FALSE(fb, ESP_FAIL, TAG, "no photo");
    const int64_t taken = esp_timer_get_time();
    shrink(fb, gray);
    esp_camera_fb_return(fb);
    improve_contrast(gray);
    dither(gray);
    const int64_t ready = esp_timer_get_time();

    const int s = connect_printer();
    ESP_RETURN_ON_FALSE(s >= 0, ESP_FAIL, TAG, "printer not reachable");
    const bool ok = send_ticket(s, gray, number);
    close(s);
    printf("TICKET %d %s: photo %lld ms, image %lld ms, sending %lld ms\n", number,
           ok ? "sent" : "NOT sent", (taken - start) / 1000, (ready - taken) / 1000,
           (esp_timer_get_time() - ready) / 1000);
    return ok ? ESP_OK : ESP_FAIL;
}

static bool pressed(void)
{
    return gpio_get_level(PIN_BUTTON) == 0 || gpio_get_level(PIN_BUTTON_ONBOARD) == 0;
}

// Waits until the button had the wanted state for the whole debounce time.
static void wait_for_button(bool down)
{
    for (int stable = 0; stable < DEBOUNCE_MS;) {
        gpio_set_level(PIN_READY, printer_address != 0);
        vTaskDelay(1);
        stable = pressed() == down ? stable + portTICK_PERIOD_MS : 0;
    }
}

static esp_err_t set_up(uint8_t **gray)
{
    // Low before the pins become outputs, so the flash cannot light up here.
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_FLASH, 0), TAG, "flash level");
    ESP_RETURN_ON_ERROR(gpio_set_level(PIN_READY, 0), TAG, "LED level");
    const gpio_config_t outputs = {
        .pin_bit_mask = 1ULL << PIN_FLASH | 1ULL << PIN_READY,
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&outputs), TAG, "outputs");
    const gpio_config_t buttons = {
        .pin_bit_mask = 1ULL << PIN_BUTTON | 1ULL << PIN_BUTTON_ONBOARD,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&buttons), TAG, "buttons");
    *gray = heap_caps_malloc(WIDTH * HEIGHT, MALLOC_CAP_SPIRAM);
    ESP_RETURN_ON_FALSE(*gray, ESP_ERR_NO_MEM, TAG, "memory");
    ESP_RETURN_ON_ERROR(esp_camera_init(&CAMERA), TAG, "camera");
    return start_access_point();
}

void app_main(void)
{
    // With the driver installed, output waits for the PC instead of being dropped.
    usb_serial_jtag_driver_config_t usb_config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    usb_config.tx_buffer_size = 4096;
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_config));
    usb_serial_jtag_vfs_use_driver();

    uint8_t *gray;
    esp_err_t err = set_up(&gray);
    if (err != ESP_OK) {
        printf("\nDONE %s\n", esp_err_to_name(err));
        return;
    }
    printf("READY camera works, waiting for the printer and the button\n");

    bool reported = false;
    for (int number = 1;;) {
        wait_for_button(false);
        wait_for_button(true);
        if (!printer_address) {
            printf("IGNORED press, the printer is not connected\n");
            continue;
        }
        gpio_set_level(PIN_READY, 0);
        err = photograph_and_print(gray, number);
        number += err == ESP_OK;
        if (!reported) {
            // Only once, so that later prints do not wait for a PC.
            reported = true;
            send_preview(gray);
            printf("\nDONE %s\n", esp_err_to_name(err));
        }
    }
}
