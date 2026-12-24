idf_component_register(SRCS "main.c"
                       PRIV_REQUIRES esp_driver_gpio esp_driver_usb_serial_jtag esp_event
                                     esp_netif esp_timer esp_wifi lwip nvs_flash)
