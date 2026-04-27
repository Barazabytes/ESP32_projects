#include "LED.h"
#include "hal_gpio.h"

LED_t led;

// Initialization Method
void led_init(uint8_t gpio_pin, bool initial_level) {
    led.gpio_pin  = gpio_pin;
    led.led_level = initial_level;

   // Passing the credentials to HAL for Hardware configuration. 
    hal_gpio_init(led.gpio_pin, HAL_GPIO_MODE_OUTPUT, HAL_GPIO_PULLUP_DISABLE, HAL_GPIO_PULLDOWN_DISABLE);

}

// switch LED state
void led_on() {
    led.led_level = 1;
    hal_gpio_write(led.gpio_pin, led.led_level);
}

void led_off() {
    led.led_level = 0;
    hal_gpio_write(led.gpio_pin, led.led_level);
}
