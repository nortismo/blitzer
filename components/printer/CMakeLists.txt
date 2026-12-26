if(NOT CMAKE_BUILD_EARLY_EXPANSION AND NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/wifi_secrets.h")
    message(FATAL_ERROR "The Wi-Fi password is missing. Copy "
                        "components/printer/wifi_secrets.h.example to "
                        "components/printer/wifi_secrets.h and fill it in.")
endif()

idf_component_register(SRCS "printer.c"
                       INCLUDE_DIRS "include"
                       PRIV_REQUIRES esp_event esp_netif esp_timer esp_wifi lwip nvs_flash ticket)
