#include "esp_err.h"
#include "esp_log.h"
#include "led_service.h"
#include "system_controller.h"

static const char *TAG = "main";

void app_main(void) {
    ESP_LOGI(TAG, "Blink Node starting");

    // Initialization of services
    led_service_init();


    

}
