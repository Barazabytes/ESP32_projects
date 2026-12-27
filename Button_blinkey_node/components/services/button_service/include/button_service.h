#pragma once

#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_err.h"

esp_err_t button_service_init(QueueHandle_t button_event_queue);
esp_err_t button_service_is_pressed();
esp_err_t button_service_is_held();

void button_service_task(void *args);