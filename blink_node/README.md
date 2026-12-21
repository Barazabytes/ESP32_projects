# blink_node

ESP-IDF modular FreeRTOS blink. Layering (arrows = "depends on"):

    main -> system_controller -> led_service -> led_driver
                 |  \-> system_states
                 \-> system_events

Build: `idf.py set-target esp32s3 && idf.py menuconfig` (Blink Node -> LED GPIO) `&& idf.py build flash monitor`
