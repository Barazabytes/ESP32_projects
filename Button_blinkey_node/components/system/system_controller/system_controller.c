#include "system_controller_config.h"
#include "system_controller.h"
#include "system_states.h"
#include "system_events.h"
#include "esp_log.h"

QueueHandle_t button_event_to_led_queue;
extern QueueHandle_t button_event_queue;

static const char *TAG = "SYSTEM_CONTROLLER";

system_states_t system_state = SYSTEM_STATE_IDLE;
system_events_t button_event;

static void send_event_to_led_service(system_events_t event) {
    if(button_event_to_led_queue == NULL) {
        ESP_LOGE(TAG, "Button event to LED queue is not initialized");
        return;
    }

    if(xQueueSend(button_event_to_led_queue, &event, portMAX_DELAY) != pdTRUE) {
        ESP_LOGE(TAG, "Failed to send event to LED service queue");
        return;
    } else {
        ESP_LOGI(TAG, "Event sent to LED service queue: %d", event);
    }
}

void system_controller_task(void *args) {
    
    while(1) {
        
        if(xQueueReceive(button_event_queue, &button_event, portMAX_DELAY) == pdTRUE) {
            switch (system_state) {
                case SYSTEM_STATE_IDLE:
                    if(button_event == SYSTEM_EVENT_BUTTON_CLICKED) {
                        send_event_to_led_service(SYSTEM_EVENT_CLICKED_TO_SLOW);
                        system_state = SYSTEM_STATE_BLINK_SLOW;
                    }
                break;
                
                case SYSTEM_STATE_BLINK_SLOW:
                    if(button_event == SYSTEM_EVENT_BUTTON_HELD) {
                        send_event_to_led_service(SYSTEM_EVENT_HELD_TO_FAST);
                        system_state = SYSTEM_STATE_BLINK_FAST;
                    }
                break;
                
                case SYSTEM_STATE_BLINK_FAST:
                    if(button_event == SYSTEM_EVENT_BUTTON_HELD) {
                        send_event_to_led_service(SYSTEM_EVENT_HELD_TO_IDLE);
                        system_state = SYSTEM_STATE_IDLE;
                    } else if(button_event == SYSTEM_EVENT_BUTTON_CLICKED) {
                        send_event_to_led_service(SYSTEM_EVENT_CLICKED_TO_SLOW);
                        system_state = SYSTEM_STATE_BLINK_SLOW;
                    }
                break;
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

esp_err_t system_controller() {
    button_event_to_led_queue = xQueueCreate(8, sizeof(system_events_t));
    
    if(xTaskCreate(system_controller_task, "System Controller Task", CONTROLLER_TASK_STACK, NULL, 5, NULL) != pdTRUE)
        return ESP_ERR_NO_MEM;

    return ESP_OK;
        
}