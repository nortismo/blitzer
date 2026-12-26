// Camera and flash.
#pragma once

#include <stdint.h>

#include "esp_err.h"

// An RGB565 image, high byte first.
typedef struct {
    const uint8_t *pixels;
    int width;
    int height;
} capture_photo_t;

// Holds the flash signal low. Call it before anything else.
esp_err_t capture_keep_flash_off(void);

// Reads the flash signal back from the pin.
int capture_flash_level(void);

esp_err_t capture_start(void);

// Takes a photo that was exposed after the call. Hand it back with capture_release().
esp_err_t capture_take(capture_photo_t *photo);
void capture_release(void);
