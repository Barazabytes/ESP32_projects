#pragma once
#include "system_events.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

#include "esp_err.h"

esp_err_t system_controller_init(QueueHandle_t button_event_queue);
void system_controller_task(void *args);