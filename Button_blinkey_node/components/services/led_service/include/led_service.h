#pragma once
#include <stdint.h>

void led_service_init();
void led_service_on  ();
void led_service_off ();

void led_blink_task(void *args);