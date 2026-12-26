#pragma once

#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

void button_service_init();
bool button_service_is_pressed();
bool button_service_is_held();

void button_service_task(void *args);