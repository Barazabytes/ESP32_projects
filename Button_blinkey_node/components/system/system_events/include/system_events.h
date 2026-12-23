#pragma once

typedef enum {
    SYSTEM_EVENT_BUTTON_CLICKED,
    SYSTEM_EVENT_BUTTON_HELD
} system_events_t;

system_events_t system_events_handler();