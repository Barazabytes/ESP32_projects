#include "system_events.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "system_states.h"
#include "led_service.h"
#include <stdint.h>

system_states_t system_state;
static system_events_t system_event;

system_events_t system_events_handler() {
    if(system_state == SYSTEM_STATE_BLINK_SLOW) {
        for(uint8_t i = 0; i < 10; i++) {
            led_service_on();
            vTaskDelay(pdMS_TO_TICKS(1500));
            led_service_off();
            vTaskDelay(pdMS_TO_TICKS(1500));
        }
        
        system_event = SYSTEM_EVENT_TIME_TO_FAST_BLINK;
    } else if(system_state == SYSTEM_STATE_BLINK_FAST) {
        for(uint8_t i = 0; i < 10; i++) {
            led_service_on();
            vTaskDelay(pdMS_TO_TICKS(500));
            led_service_off();
            vTaskDelay(pdMS_TO_TICKS(500));
        }

        system_event = SYSTEM_EVENT_TIME_TO_SLOW_BLINK;
    }

    return system_event;
}