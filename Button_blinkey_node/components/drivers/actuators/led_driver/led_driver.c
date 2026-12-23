#include "led_driver.h"
#include "driver/gpio.h"
#include "esp_log.h"

esp_err_t led_driver_init(gpio_num_t LED_PIN) {
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << LED_PIN,
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };

    esp_err_t check = gpio_config(&cfg);

    return check;
}

esp_err_t led_on(led_driver_t *led) {
    return gpio_set_level(led->LED_PIN, 1);
}

esp_err_t led_off(led_driver_t *led) {
    return gpio_set_level(led->LED_PIN, 0);
}
