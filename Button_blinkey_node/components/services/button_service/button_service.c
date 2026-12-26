#include "button_service_config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "button_service.h"
#include "system_events.h"
#include "freertos/task.h"
#include "button_driver.h"
#include "esp_err.h"
#include "esp_log.h"
#include <stdbool.h>

static const char *TAG = "BUTTON_SERVICE";

system_events_t system_button_event;
static button_driver_t button;
QueueHandle_t button_event_queue;

// Local function to post events to the queue
static void post_event(system_events_t type) {
    if(button_event_queue == NULL) {
        ESP_LOGE(TAG, "Button event queue is not initialized");
        return;
    } else if(type != SYSTEM_EVENT_BUTTON_CLICKED && type != SYSTEM_EVENT_BUTTON_HELD) {
        ESP_LOGE(TAG, "Invalid event type");
        return;
    }

    if(xQueueSend(button_event_queue, &type, portMAX_DELAY) != pdTRUE) {
        ESP_LOGE(TAG, "Failed to post event to queue");
    }
}

void button_service_init() {

    button_event_queue = xQueueCreate(8, sizeof(system_events_t));
    
    button.BUTTON_PIN = c_BUTTON_PIN;

    esp_err_t check = button_driver_init(&button);
    if(check == ESP_OK) ESP_LOGI(TAG, "Button driver and Service are initialized successfully");
    else ESP_LOGE(TAG, "Button driver & Service initialization failed with error : %s", esp_err_to_name(check));

    if(xTaskCreate(button_service_task, "button_service_task", TASK_SIZE, NULL, TASK_PRIORITY_LEVEL, NULL) != pdPASS) {
        ESP_LOGE(TAG, "Failed to create button service task");
    }
}

bool button_service_is_pressed() {
    if(is_button_pressed(&button)) {
        uint32_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button)) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        
        if((xTaskGetTickCount() - start_time) <= pdMS_TO_TICKS(c_BUTTON_CLICK_TIME_ms)) {
            ESP_LOGI(TAG, "Button is being clicked");
            return true;
        }

    }

    return false;
}

bool button_service_is_held() {
    if(is_button_pressed(&button)) {
        uint32_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button)) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        if((xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_HOLD_TIME_ms)) {
            ESP_LOGI(TAG, "Button is being held down");
            return true;
        }
    
    }

    return false;
}

void button_service_task(void *args) {
    while(1) {
        if(button_service_is_pressed()) {
            post_event(SYSTEM_EVENT_BUTTON_CLICKED);
        }
        else if(button_service_is_held()) {
            post_event(SYSTEM_EVENT_BUTTON_HELD);
        }
    }
}
