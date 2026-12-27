#include "button_driver.h"
#include "driver/gpio.h"
#include "esp_err.h"

esp_err_t button_driver_init(button_driver_t *button_driver) {
    if(button_driver == NULL) return ESP_ERR_INVALID_ARG;
    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << button_driver->BUTTON_PIN,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    esp_err_t check = gpio_config(&io_conf);
    return check;
}

esp_err_t is_button_pressed(button_driver_t *button_driver) {
    if(button_driver == NULL) return ESP_ERR_INVALID_ARG;
    if(gpio_get_level(button_driver->BUTTON_PIN) == 0) return ESP_OK;
    else return ESP_FAIL;
}
