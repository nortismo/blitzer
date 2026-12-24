// Experiment 0001: identify the camera sensor, check its data lines and send a photo
// over USB. tools/read_board.py resets the board and receives the result.

#include <stdio.h>
#include <string.h>

#include "driver/i2c_master.h"
#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_camera.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_psram.h"
#include "esp_rom_crc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "mbedtls/base64.h"

static const char *TAG = "experiment";

// Pins: DFR0975-U schematic V1.3, connector P1; same as the table on the DFRobot wiki.
#define PIN_SDA 1
#define PIN_SCL 2

static const camera_config_t BASE_CONFIG = {
    .pin_pwdn = -1,   // pulled down on the board
    .pin_reset = -1,  // pulled up on the board
    .pin_xclk = 45,
    .pin_sccb_sda = PIN_SDA,
    .pin_sccb_scl = PIN_SCL,
    // The driver counts its 8 data lines D0-D7; the connector calls them Y2-Y9.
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
    .pixel_format = PIXFORMAT_RGB565,  // supported by every candidate sensor
    .frame_size = FRAMESIZE_QVGA,
    .jpeg_quality = 10,
    .fb_count = 1,
    .fb_location = CAMERA_FB_IN_PSRAM,
    .grab_mode = CAMERA_GRAB_WHEN_EMPTY,
};

// Boards up to V1.1 have an AXP313A that must switch on the camera supply. Later boards
// have fixed regulators. Address, registers and voltages: github.com/cdjq/DFRobot_AXP313A
#define AXP313A_ADDR 0x36

static esp_err_t enable_camera_power(void)
{
    i2c_master_bus_handle_t bus;
    const i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = PIN_SDA,
        .scl_io_num = PIN_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&bus_config, &bus), TAG, "I2C bus");

    esp_err_t err = i2c_master_probe(bus, AXP313A_ADDR, 100);
    ESP_LOGI(TAG, "AXP313A probe: %s", esp_err_to_name(err));
    if (err == ESP_OK) {
        i2c_master_dev_handle_t dev;
        const i2c_device_config_t dev_config = {
            .device_address = AXP313A_ADDR,
            .scl_speed_hz = 100000,
        };
        ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(bus, &dev_config, &dev), TAG, "AXP313A");
        // Set the voltages before enabling the outputs: 1.2 V core, 2.8 V analog and I/O.
        const uint8_t writes[][2] = {{0x16, 7}, {0x17, 23}, {0x10, 0x19}};
        for (int i = 0; i < 3; i++) {
            ESP_RETURN_ON_ERROR(i2c_master_transmit(dev, writes[i], 2, 100), TAG, "AXP313A write");
        }
        ESP_LOGI(TAG, "AXP313A: camera power enabled");
        vTaskDelay(pdMS_TO_TICKS(100));
        ESP_RETURN_ON_ERROR(i2c_master_bus_rm_device(dev), TAG, "I2C device");
    }
    return i2c_del_master_bus(bus);
}

// One header line, base64 lines with a prefix so log output cannot be mistaken for
// data, and one end line. The script checks length and CRC.
static void send_image(const char *name, const uint8_t *data, size_t len, int width, int height)
{
    printf("\nIMG_BEGIN %s %d %d %u %08lx\n", name, width, height, (unsigned)len,
           (unsigned long)esp_rom_crc32_le(0, data, len));
    for (size_t pos = 0; pos < len; pos += 90) {
        unsigned char line[128];
        size_t written;
        const size_t chunk = len - pos < 90 ? len - pos : 90;
        mbedtls_base64_encode(line, sizeof(line), &written, data + pos, chunk);
        printf("D:%s\n", line);
    }
    printf("IMG_END %s\n", name);
}

// Look for data lines that are stuck or shorted together, using an uncompressed frame of
// a varied scene. The driver's colour bars are no help: for the GC2145, set_colorbar()
// does nothing and still reports success.
static esp_err_t check_data_lines(const camera_fb_t *fb)
{
    // Count each byte value first: comparing bits for every byte takes seconds.
    size_t count[256] = {0};
    for (size_t i = 0; i < fb->len; i++) {
        count[fb->buf[i]]++;
    }

    size_t ones[8] = {0};
    size_t differ[8][8] = {0};
    for (int byte = 0; byte < 256; byte++) {
        for (int a = 0; a < 8; a++) {
            ones[a] += ((byte >> a) & 1) * count[byte];
            for (int b = a + 1; b < 8; b++) {
                differ[a][b] += (((byte >> a) ^ (byte >> b)) & 1) * count[byte];
            }
        }
    }

    // A healthy line is 1 in 1-99 % of all bytes and differs from each other line in
    // more than 1 % of them.
    const size_t limit = fb->len / 100;
    bool ok = true;
    printf("DATA_LINES high%%:");
    for (int a = 0; a < 8; a++) {
        printf(" D%d=%u", a, (unsigned)(ones[a] * 100 / fb->len));
        ok &= ones[a] > limit && ones[a] < fb->len - limit;
    }
    size_t least = fb->len;
    for (int a = 0; a < 8; a++) {
        for (int b = a + 1; b < 8; b++) {
            least = differ[a][b] < least ? differ[a][b] : least;
        }
    }
    ok &= least > limit;
    printf(" least_difference%%=%u %s\n", (unsigned)(least * 100 / fb->len), ok ? "ok" : "BAD");
    return ok ? ESP_OK : ESP_FAIL;
}

static esp_err_t capture(const char *name, int frames_to_skip)
{
    // Skipped frames give the new setting and the automatic exposure time to settle.
    for (int i = 0; i < frames_to_skip; i++) {
        camera_fb_t *old = esp_camera_fb_get();
        if (old) {
            esp_camera_fb_return(old);
        }
    }
    camera_fb_t *fb = esp_camera_fb_get();
    ESP_RETURN_ON_FALSE(fb, ESP_FAIL, TAG, "%s: no frame", name);

    esp_err_t err = ESP_OK;
    if (fb->format == PIXFORMAT_JPEG) {
        send_image(name, fb->buf, fb->len, fb->width, fb->height);
    } else {
        err = check_data_lines(fb);
        uint8_t *jpg = NULL;
        size_t len = 0;
        if (frame2jpg(fb, 90, &jpg, &len)) {
            send_image(name, jpg, len, fb->width, fb->height);
        } else {
            ESP_LOGE(TAG, "%s: JPEG conversion failed", name);
            err = ESP_FAIL;
        }
        free(jpg);
    }
    esp_camera_fb_return(fb);
    return err;
}

static esp_err_t run(void)
{
    ESP_LOGI(TAG, "PSRAM: %u bytes", (unsigned)esp_psram_get_size());
    ESP_RETURN_ON_ERROR(enable_camera_power(), TAG, "camera power");

    // First start: small image in a common format, only to identify the sensor.
    camera_config_t config = BASE_CONFIG;
    ESP_RETURN_ON_ERROR(esp_camera_init(&config), TAG, "camera init (identify)");
    sensor_t *sensor = esp_camera_sensor_get();
    camera_sensor_info_t *info = esp_camera_sensor_get_info(&sensor->id);
    ESP_RETURN_ON_FALSE(info, ESP_FAIL, TAG, "unknown sensor, PID 0x%04x", sensor->id.PID);
    printf("SENSOR name=%s pid=0x%04x ver=0x%02x addr=0x%02x max=%dx%d jpeg=%d\n", info->name,
           sensor->id.PID, sensor->id.VER, sensor->slv_addr, resolution[info->max_size].width,
           resolution[info->max_size].height, info->support_jpeg);

    // Second start: a larger image, compressed by the sensor if it can do that.
    ESP_RETURN_ON_ERROR(esp_camera_deinit(), TAG, "camera deinit");
    config.pixel_format = info->support_jpeg ? PIXFORMAT_JPEG : PIXFORMAT_RGB565;
    config.frame_size = info->support_jpeg ? FRAMESIZE_UXGA : FRAMESIZE_SVGA;
    if (config.frame_size > info->max_size) {
        config.frame_size = info->max_size;
    }
    ESP_RETURN_ON_ERROR(esp_camera_init(&config), TAG, "camera init (capture)");
    return capture("photo", 20);
}

void app_main(void)
{
    // With the driver installed, output waits for the PC instead of being dropped.
    usb_serial_jtag_driver_config_t usb_config = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    usb_config.tx_buffer_size = 4096;
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_config));
    usb_serial_jtag_vfs_use_driver();

    const esp_err_t err = run();
    printf("\nDONE %s\n", esp_err_to_name(err));
}
