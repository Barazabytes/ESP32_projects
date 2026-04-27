#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t gpio_pin;
    bool    led_level;
} switch_module_t;


void switch_module_init(uint8_t gpio_pin);