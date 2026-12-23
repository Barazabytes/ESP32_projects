#include "button_driver.h"
#include "button_service.h"
#include "button_service_config.h"
#include "esp_log.h"

const char *TAG = "BUTTON_SERVICE";

button_driver_t button;

void button_service_init() {
    button.BUTTON_PIN = c_BUTTON_PIN;
    esp_err_t check = button_driver_init(&button);
    if(check == ESP_OK) ESP_LOGI(TAG, "Button driver initialized successfully");
    else ESP_LOGE(TAG, "Button driver initialization failed with error code: %d", check);
}

bool button_service_is_pressed() {
    ESP_LOGI(TAG, "Checking if button is pressed");
    if(is_button_pressed(&button)) {
        uint32_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button)) {
            if((xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_CLICK_TIME_ms)) {
                ESP_LOGI(TAG, "Button is being clicked");
                return true;
            }
        }
        
    } else {
        ESP_LOGI(TAG, "Button is not being clicked");
        return false;
    }
}

bool button_service_is_held() {
    ESP_LOGI(TAG, "Checking if button is held");
    if(is_button_pressed(&button)) {
        ESP_LOGI(TAG, "Button is being held down");
        uint32_t start_time = xTaskGetTickCount();
        while(is_button_pressed(&button)) {
            if((xTaskGetTickCount() - start_time) >= pdMS_TO_TICKS(c_BUTTON_HOLD_TIME_ms)) 
                return true;
        }

    } else {
        ESP_LOGI(TAG, "Button is not being held down");
        return false;
    }
}