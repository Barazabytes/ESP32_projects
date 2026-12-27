#pragma once
#include <stdint.h>
#include "esp_err.h"

esp_err_t led_service_init(QueueHandle_t button_event_to_led_queue);
esp_err_t led_service_on  ();
esp_err_t led_service_off ();

void led_blink_task(void *args);