#include "esp_err.h"
#include "esp_log.h"
#include "led_service.h"
#include "system_controller.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


static const char *TAG = "main";

void app_main(void) {
    ESP_LOGI(TAG, "Blink Node starting");

    // Initialization of services
    led_service_init();
    
    while(1) {
        system_events_t system_event = system_events_handler();   
        system_controller(system_event);
    
        vTaskDelay(pdMS_TO_TICKS(200));
    }

}
