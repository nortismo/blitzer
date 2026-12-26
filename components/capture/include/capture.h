// Camera and flash.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

// An RGB565 image, high byte first.
typedef struct {
    const uint8_t *pixels;
    int width;
    int height;
    bool flash;  // Whether the flash fired. Also set if there is no photo.
} capture_photo_t;

// Holds the flash signal low until the first flash. Call it before anything else.
esp_err_t capture_init_flash(void);

// Whether a photo taken now would get a flash. May be called from any task.
bool capture_flash_ready(void);

// Reads the flash signal back from the pin.
int capture_flash_level(void);

// How long the last flash was on. Valid once it is off.
int64_t capture_flash_on_time_us(void);

esp_err_t capture_start(void);

// Fires the flash, unless it is pausing, and takes a photo that was exposed after the call.
// Hand it back with capture_release().
esp_err_t capture_take(capture_photo_t *photo);
void capture_release(void);
