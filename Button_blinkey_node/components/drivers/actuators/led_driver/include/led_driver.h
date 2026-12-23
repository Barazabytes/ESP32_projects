#pragma once

#include "driver/gpio.h"
#include <stdbool.h>
#include "esp_err.h"

typedef struct {
    gpio_num_t LED_PIN;
} led_driver_t;

esp_err_t led_driver_init(gpio_num_t LED_PIN);
esp_err_t led_on         (led_driver_t *led);
esp_err_t led_off        (led_driver_t *led);