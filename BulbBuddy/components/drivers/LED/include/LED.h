#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t gpio_pin;
    bool    led_level;
} LED_t;


// Initialization Method
void led_init(uint8_t gpio_pin, bool initial_level);

// Toggle LED state
void led_off();
void led_on ();