idf_component_register(SRCS "capture.c" "flash.c" "flash_rules.c"
                       INCLUDE_DIRS "include"
                       PRIV_REQUIRES esp_driver_gpio esp_timer)
