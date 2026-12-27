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

extern system_events_t system_button_event;
static button_driver_t button;
static QueueHandle_t button_event_queue_copy;

// Local function to post events to the queue
static void post_event(system_events_t type) {
    if(button_event_queue_copy == NULL) {
        ESP_LOGE(TAG, "Button event queue is not initialized");
        return;
    } else if(type != SYSTEM_EVENT_BUTTON_CLICKED && type != SYSTEM_EVENT_BUTTON_HELD) {
        ESP_LOGE(TAG, "Invalid event type");
        return;
    }

    if(xQueueSend(button_event_queue_copy, &type, portMAX_DELAY) != pdTRUE)
        ESP_LOGE(TAG, "Failed to post event to queue");
    else
        ESP_LOGI(TAG, "Event posted to queue: %d", type);
    
}

esp_err_t button_service_init(QueueHandle_t button_event_queue) {
    if(!button_event_queue) {
        ESP_LOGE(TAG, "Button event queue is not initialized");
        return ESP_ERR_NO_MEM;
    }
    button_event_queue_copy = button_event_queue;

    button.BUTTON_PIN = c_BUTTON_PIN;
    esp_err_t check = button_driver_init(&button);
    if(check == ESP_OK) ESP_LOGI(TAG, "Button driver and Service are initialized successfully");
    else {
        ESP_LOGE(TAG, "Button driver & Service initialization failed with error : %s", esp_err_to_name(check));
        return check;
    }

    if(xTaskCreate(button_service_task, "button_service_task", TASK_SIZE, NULL, TASK_PRIORITY_LEVEL, NULL) != pdPASS) {
        ESP_LOGE(TAG, "Failed to create button service task");
        return ESP_ERR_NO_MEM;
    }
    
    return ESP_OK;
}

esp_err_t button_service_is_pressed() {
    if(is_button_pressed(&button) == ESP_OK) {
        TickType_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button) == ESP_OK) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        
        if((xTaskGetTickCount() - start_time) <= pdMS_TO_TICKS(c_BUTTON_CLICK_TIME_ms) && (xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_DEBOUNCE_TIME_ms)){
            ESP_LOGI(TAG, "Button is being clicked");
            return ESP_OK;
        }

    }

    return ESP_FAIL;
}

esp_err_t button_service_is_held() {
    if(is_button_pressed(&button) == ESP_OK) {
        TickType_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button) == ESP_OK) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        if((xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_HOLD_TIME_ms)) {
            ESP_LOGI(TAG, "Button is being held down");
            return ESP_OK;
        }
    
    }

    return ESP_FAIL;
}

void button_service_task(void *args) {
    while(1) {
        if(is_button_pressed(&button) == ESP_OK) {
            TickType_t start_time = xTaskGetTickCount();

            // Wait until button is released
            while(is_button_pressed(&button) == ESP_OK) {
                vTaskDelay(pdMS_TO_TICKS(10));
            }

            TickType_t duration = xTaskGetTickCount() - start_time;
            if(duration >= pdMS_TO_TICKS(c_BUTTON_HOLD_TIME_ms))
                post_event(SYSTEM_EVENT_BUTTON_HELD);

            else if(duration >= pdMS_TO_TICKS(c_BUTTON_DEBOUNCE_TIME_ms) && duration <= pdMS_TO_TICKS(c_BUTTON_CLICK_TIME_ms))
                post_event(SYSTEM_EVENT_BUTTON_CLICKED);

        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
