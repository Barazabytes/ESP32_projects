#include "freertos/FreeRTOS.h"
#include "button_service.h"
#include "system_events.h"
#include "freertos/task.h"
#include "system_states.h"
#include "led_service.h"

extern system_states_t system_state;
static system_events_t system_event;

system_events_t system_events_handler() {
    if(system_state == SYSTEM_STATE_BLINK_SLOW) {
        while(!button_service_is_held()) {
            led_service_on();
            vTaskDelay(pdMS_TO_TICKS(1000));
            led_service_off();
            vTaskDelay(pdMS_TO_TICKS(1000));
        }

        system_event = SYSTEM_EVENT_BUTTON_HELD;


    } else if(system_state == SYSTEM_STATE_BLINK_FAST) {
        while(1) {
            led_service_on();
            vTaskDelay(pdMS_TO_TICKS(250));
            led_service_off();
            vTaskDelay(pdMS_TO_TICKS(250));
        
            if(button_service_is_pressed()) {
                system_event = SYSTEM_EVENT_BUTTON_CLICKED;
                break;
            } else if(button_service_is_held()) {
                system_event = SYSTEM_EVENT_BUTTON_HELD;
                break;
            }
        
        }



    } else if(system_state == SYSTEM_STATE_IDLE) {
        led_service_off();
        while(!button_service_is_pressed()) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        system_event = SYSTEM_EVENT_BUTTON_CLICKED;
    }

    return system_event;
}