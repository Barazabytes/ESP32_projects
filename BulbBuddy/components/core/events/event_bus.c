#include "event_bus.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"


QueueHandle_t send_state;
QueueHandle_t get_state;

extern void event_bus_task();

// Method to initialize the event bus
void event_bus_init() {
    send_state = xQueueCreate(10, sizeof(int));
    get_state  = xQueueCreate(10, sizeof(int));

    xTaskCreatePinnedToCore(event_bus_task, "Event Bus Task", 2048, NULL, 5, NULL, 1);
}

// Bus relay method to publish an event
void event_bus_relay() {
    int state;
    if(xQueueReceive(send_state, &state, pdMS_TO_TICKS(10)))
        xQueueSend(get_state, &state, pdMS_TO_TICKS(10));   
}