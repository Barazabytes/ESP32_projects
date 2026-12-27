#include <stdio.h>
#include "system_controller.h"
#include "button_service.h"
#include "led_service.h"
#include "esp_err.h"

void app_main(void) {
    ESP_ERROR_CHECK(button_service_init());
    ESP_ERROR_CHECK(system_controller());
    ESP_ERROR_CHECK(led_service_init());
}