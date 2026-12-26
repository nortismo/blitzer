#include "capture.h"

#include "esp_camera.h"
#include "esp_check.h"
#include "flash.h"

static const char *TAG = "capture";

// Pins from docs/hardware.md, settings as tested in experiment 0005.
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

static camera_fb_t *frame;

esp_err_t capture_init_flash(void)
{
    return flash_init();
}

bool capture_flash_ready(void)
{
    return flash_ready();
}

int capture_flash_level(void)
{
    return flash_level();
}

int64_t capture_flash_on_time_us(void)
{
    return flash_on_time_us();
}

esp_err_t capture_start(void)
{
    return esp_camera_init(&CAMERA);
}

esp_err_t capture_take(capture_photo_t *photo)
{
    // At the moment of the press, not matched to the exposure (issue 3).
    *photo = (capture_photo_t){.flash = flash_fire()};

    // The first frame may be older than the press, and the second one may have begun
    // before it.
    for (int i = 0; i < 2; i++) {
        camera_fb_t *old = esp_camera_fb_get();
        ESP_RETURN_ON_FALSE(old, ESP_ERR_TIMEOUT, TAG, "the camera sends no image");
        esp_camera_fb_return(old);
    }
    frame = esp_camera_fb_get();
    ESP_RETURN_ON_FALSE(frame, ESP_ERR_TIMEOUT, TAG, "the camera sends no image");
    photo->pixels = frame->buf;
    photo->width = (int)frame->width;
    photo->height = (int)frame->height;
    return ESP_OK;
}

void capture_release(void)
{
    esp_camera_fb_return(frame);
    frame = NULL;
}
