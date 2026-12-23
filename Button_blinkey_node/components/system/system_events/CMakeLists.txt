idf_component_register( SRCS "system_events.c"
                        INCLUDE_DIRS "include"
                        REQUIRES system_states
                                 button_service
                                 led_service)
