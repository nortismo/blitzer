idf_component_register(SRCS "debounce.c" "press_length.c" "press_rules.c" "ready_light.c"
                            "trigger.c"
                       INCLUDE_DIRS "include"
                       PRIV_REQUIRES esp_driver_gpio esp_timer)
