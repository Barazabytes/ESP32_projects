#include "led_service_config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "system_events.h"
#include "led_service.h"
#include "led_driver.h"
#include "esp_log.h"

static const char *TAG = "LED_SERVICE";
static led_driver_t led_service;

extern QueueHandle_t button_event_to_led_queue;

esp_err_t led_service_init() {
    led_service.LED_PIN = c_LED_PIN;

    esp_err_t check = led_driver_init(&led_service);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led Driver and Services are up and running!");
    else {
        ESP_LOGE(TAG, "Led Driver configuration & service failed to start %s", esp_err_to_name(check));
        return ESP_FAIL;
    }

    if(xTaskCreate(led_blink_task, "LED blink task", LED_TASK_STACK, NULL, LED_TASK_PRIORITY, NULL) != pdTRUE) {
        ESP_LOGE(TAG, "Failed to Initialize Blink LED Task");
        return ESP_FAIL;
    }

    return ESP_OK;
}

esp_err_t led_service_on  () {
    esp_err_t check = led_on(&led_service);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led On");
    else ESP_LOGW(TAG, "Failed to switch On");
    return check;
}

esp_err_t led_service_off () {
    esp_err_t check = led_off(&led_service);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led Off");
    else ESP_LOGW(TAG, "Failed to switch Off");
    return check;
}

void led_blink_task(void *args) {
    system_events_t event;
    TickType_t wait  = portMAX_DELAY;   /* idle: sleep until a command arrives */
    bool       level = false;

    while(1) {
        if(xQueueReceive(button_event_to_led_queue, &event, wait) == pdTRUE) {
            /* A command arrived: change the mode. */
            switch(event) {
                case SYSTEM_EVENT_CLICKED_TO_SLOW:
                    wait  = pdMS_TO_TICKS(1000);    /* half period */
                    level = true;                   /* start with LED on */
                break;

                case SYSTEM_EVENT_HELD_TO_FAST:
                    wait  = pdMS_TO_TICKS(250);
                    level = true;
                break;

                case SYSTEM_EVENT_HELD_TO_IDLE:
                    wait  = portMAX_DELAY;          /* stop blinking */
                    level = false;
                break;

                default:
                    break;                       /* not for us: wait again */
            }
        } else {
            /* Timeout: the half period elapsed with no new command. */
            level = !level;
        }

        if(level) led_service_on(&led_service);
        else      led_service_off(&led_service);
    }
}
