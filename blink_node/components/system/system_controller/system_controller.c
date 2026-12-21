#include "system_controller.h"
#include "system_states.h"

system_states_t system_state = SYSTEM_STATE_BLINK_SLOW;

void system_controller_post(system_events_t event) {
    switch (event) {
        case SYSTEM_EVENT_TIME_TO_FAST_BLINK:
            system_state = SYSTEM_STATE_BLINK_FAST;
        break;
        
        case SYSTEM_EVENT_TIME_TO_SLOW_BLINK:
            system_state = SYSTEM_STATE_BLINK_SLOW;
        break;
        
    }
}