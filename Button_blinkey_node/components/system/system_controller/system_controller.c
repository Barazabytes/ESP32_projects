#include "system_controller.h"
#include "system_states.h"
#include "system_events.h"

system_states_t system_state = SYSTEM_STATE_BLINK_SLOW;

void system_controller(system_events_t event) {
    switch (event) {
        case SYSTEM_EVENT_BUTTON_CLICKED:
            system_state = SYSTEM_STATE_BLINK_FAST;
        break;
        
        case SYSTEM_EVENT_BUTTON_HELD:
            system_state = SYSTEM_STATE_BLINK_SLOW;
        break;
        
    }
}