#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "switch_module.h"
#include "LED.h"

switch_module_t switch_module;

extern void switch_task();

void switch_module_init(uint8_t gpio_pin) {
    switch_module.gpio_pin = gpio_pin;
    switch_module.led_level = 0;

    led_init(switch_module.gpio_pin, switch_module.led_level);

    xTaskCreatePinnedToCore(switch_task, "Switch Task", 2048, NULL, 5, NULL, 1);
}