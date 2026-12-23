#include "led_service_config.h"
#include "led_service.h"
#include "led_driver.h"
#include "esp_log.h"

static const char *TAG = "LED_SERVICE";
static led_driver_t led_service;

void led_service_init() {
    led_service.LED_PIN = c_LED_PIN;
    esp_err_t check = led_driver_init(led_service.LED_PIN);
    if(check == ESP_OK) ESP_LOGI(TAG, "Led Driver and Services are up and running!");
    else ESP_LOGE(TAG, "Led Driver configuration failed, service failed to start");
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