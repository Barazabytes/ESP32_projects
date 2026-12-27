#pragma once
#include <stdint.h>
#include "esp_err.h"

esp_err_t led_service_init();
esp_err_t led_service_on  ();
esp_err_t led_service_off ();

void led_blink_task(void *args);