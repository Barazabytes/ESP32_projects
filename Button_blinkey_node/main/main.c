#include <stdio.h>
#include "system_controller.h"
#include "button_service.h"
#include "led_service.h"


void app_main(void) {
    button_service_init();
    led_service_init();
    
    while(1) {
        system_events_t event = system_events_handler();
        system_controller(event);
    
    }
}
