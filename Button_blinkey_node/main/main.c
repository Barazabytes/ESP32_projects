#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "system_controller.h"
#include "freertos/queue.h"
#include "button_service.h"
#include "system_events.h"
#include "led_service.h"
#include "esp_err.h"

QueueHandle_t button_event_to_led_queue;
QueueHandle_t button_event_queue;

void app_main(void) {

    button_event_to_led_queue = xQueueCreate(10, sizeof(system_events_t));
    button_event_queue = xQueueCreate(10, sizeof(system_events_t));

    ESP_ERROR_CHECK(button_service_init(button_event_queue));
    ESP_ERROR_CHECK(system_controller_init(button_event_queue, button_event_to_led_queue));
    ESP_ERROR_CHECK(led_service_init(button_event_to_led_queue));
}