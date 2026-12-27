#pragma once

#include <stdint.h>
#include "esp_err.h"
#include <stdbool.h>

typedef struct {
    uint8_t BUTTON_PIN;
} button_driver_t;

esp_err_t button_driver_init(button_driver_t *button_driver);
esp_err_t is_button_pressed (button_driver_t *button_driver);