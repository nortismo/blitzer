// Wi-Fi network for the printer, and sending tickets to it.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

// Starts the network. `on_change` is called whenever the printer joins or leaves.
esp_err_t printer_start(void (*on_change)(bool connected));

// Sends a ticket made by ticket_draw(). Gives up after 15 seconds and never sends a ticket
// twice. ESP_OK means that the connection took all data, not that the paper came out.
esp_err_t printer_send(const uint8_t *dots);
