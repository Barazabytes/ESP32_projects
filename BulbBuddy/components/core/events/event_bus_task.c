#include "event_bus.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void event_bus_task() {
    while (1){
        event_bus_relay();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    
}