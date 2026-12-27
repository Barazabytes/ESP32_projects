#include "system_controller_config.h"
#include "system_controller.h"
#include "system_states.h"
#include "system_events.h"
#include "esp_log.h"

static const char *TAG = "SYSTEM_CONTROLLER";

// Queue handles for communication between tasks
static QueueHandle_t button_event_to_led_queue_copy;
static QueueHandle_t button_event_queue_copy;


// Current state of the system and the last button event received
system_states_t system_state = SYSTEM_STATE_IDLE;
system_events_t button_event;


// Local function to send events to the LED service queue
static void send_event_to_led_service(system_events_t event) {
    if(button_event_to_led_queue_copy == NULL) {
        ESP_LOGE(TAG, "Button event to LED queue is not initialized");
        return;
    }

    if(xQueueSend(button_event_to_led_queue_copy, &event, portMAX_DELAY) != pdTRUE) {
        ESP_LOGE(TAG, "Failed to send event to LED service queue");
        return;
    } else {
        ESP_LOGI(TAG, "Event sent to LED service queue: %d", event);
    }
}


// System controller task that manages the state transitions based on button events
void system_controller_task(void *args) {
    
    while(1) {
        
        if(xQueueReceive(button_event_queue_copy, &button_event, portMAX_DELAY) == pdTRUE) {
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


// System controller initialization function that sets up the button event queue and creates the system controller task
esp_err_t system_controller_init(QueueHandle_t button_event_queue, QueueHandle_t button_event_to_led_queue) {
    if(!button_event_queue) {
        ESP_LOGE(TAG, "Button event queue is not initialized");
        return ESP_ERR_INVALID_ARG;
    } else if(!button_event_to_led_queue) {
        ESP_LOGE(TAG, "Button event to LED queue is not initialized");
        return ESP_ERR_INVALID_ARG;
    }

    button_event_queue_copy = button_event_queue;
    button_event_to_led_queue_copy = button_event_to_led_queue;

    if(xTaskCreate(system_controller_task, "System Controller Task", CONTROLLER_TASK_STACK, NULL, 5, NULL) != pdTRUE)
        return ESP_ERR_NO_MEM;

    return ESP_OK;
        
}
