#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "button_driver.h"
#include "button_service.h"
#include "button_service_config.h"
#include "esp_log.h"
#include <stdbool.h>

static const char *TAG = "BUTTON_SERVICE";

static button_driver_t button;

void button_service_init() {
    button.BUTTON_PIN = c_BUTTON_PIN;
    esp_err_t check = button_driver_init(&button);
    if(check == ESP_OK) ESP_LOGI(TAG, "Button driver and Service are initialized successfully");
    else ESP_LOGE(TAG, "Button driver initialization failed with error code: %d", check);
}

bool button_service_is_pressed() {
    ESP_LOGI(TAG, "Checking if button is pressed");
    if(is_button_pressed(&button)) {
        uint32_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button)) {
            vTaskDelay(pdMS_TO_TICKS(10));
            if((xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_CLICK_TIME_ms) && (xTaskGetTickCount() - start_time) < pdMS_TO_TICKS(c_BUTTON_HOLD_TIME_ms)) {
                ESP_LOGI(TAG, "Button is being clicked");
                return true;
            }
        }

    } else {
        ESP_LOGI(TAG, "Button is not being clicked");
        return false;
    }

    return false;
}

bool button_service_is_held() {
    ESP_LOGI(TAG, "Checking if button is held");
    if(is_button_pressed(&button)) {
        ESP_LOGI(TAG, "Button is being held down");
        uint32_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button)) {
            vTaskDelay(pdMS_TO_TICKS(10));
            if((xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_HOLD_TIME_ms)) 
                return true;
        }

    } else {
        ESP_LOGI(TAG, "Button is not being held down");
        return false;
    }

    return false;
}