# wifi_secrets.h comes from experiment 0004, so the password exists only once.
idf_component_register(SRCS "main.c"
                       INCLUDE_DIRS "." "../../0004-printer/main"
                       PRIV_REQUIRES esp_driver_gpio esp_driver_usb_serial_jtag esp_event
                                     esp_netif esp_timer esp_wifi lwip mbedtls nvs_flash)
