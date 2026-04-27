#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "switch_module.h"
#include "event_bus.h"
#include "LED.h"

extern QueueHandle_t get_state; 

uint8_t state;

void switch_task() {
    while (1){
        if(xQueueReceive(get_state, &state, pdMS_TO_TICKS(10))) {
            if(state == 0)
                led_on();
            else if(state == 1)
                led_off();
            // else if(state == 2)
            //     led_on();
            // else if(state == 3)
            //     led_off();
        }
    }
    
}