idf_component_register(SRCS "led_service.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_gpio led_driver system_events)
