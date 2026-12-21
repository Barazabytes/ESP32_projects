#pragma once
#include <stdint.h>

typedef enum {
    SYSTEM_EVENT_TIME_TO_FAST_BLINK,
    SYSTEM_EVENT_TIME_TO_SLOW_BLINK
} system_events_t;

system_events_t system_events_handler();