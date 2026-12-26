#include "led_service_config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "system_events.h"
#include "led_service.h"
#include "led_driver.h"
#include "esp_log.h"

static const char *TAG = "LED_SERVICE";
static led_driver_t led_service;
system_events_t system_event;

extern QueueHandle_t button_event_to_led_queue;

void led_service_init() {
    led_service.LED_PIN = c_LED_PIN;
    esp_err_t check = led_driver_init(&led_service);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led Driver and Services are up and running!");
    else ESP_LOGE(TAG, "Led Driver configuration & service failed to start %s", esp_err_to_name(check));

    if(xTaskCreate(led_blink_task, "LED blink task", LED_TASK_STACK, NULL, LED_TASK_PRIORITY, NULL) != pdTRUE)
        ESP_LOGE(TAG, "Failed to Initialize Blink LED Task");

}



void led_service_on  () {
    esp_err_t check = led_on(&led_service);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led On");
    else ESP_LOGW(TAG, "Failed to switch On");
}

void led_service_off () {
    esp_err_t check = led_off(&led_service);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led Off");
    else ESP_LOGW(TAG, "Failed to switch Off");
}

void led_blink_task(void *args) {
    while(1) {
        xQueueReceive(button_event_to_led_queue, &system_event, portMAX_DELAY);
        
        switch (system_event){
            case SYSTEM_EVENT_CLICKED_TO_SLOW:
                led_service_on();
                vTaskDelay(pdMS_TO_TICKS(1000));
                led_service_off();
                vTaskDelay(pdMS_TO_TICKS(1000));
            break;
            
            case SYSTEM_EVENT_HELD_TO_FAST:
                led_service_on();
                vTaskDelay(pdMS_TO_TICKS(250));
                led_service_off();
                vTaskDelay(pdMS_TO_TICKS(250));
            break;
            
            case SYSTEM_EVENT_HELD_TO_IDLE:
                led_service_off();
            break;
            
            default:
            break;
        }
    }
}