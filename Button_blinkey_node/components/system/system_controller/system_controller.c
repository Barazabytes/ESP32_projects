#include "system_controller.h"
#include "system_states.h"
#include "system_events.h"

system_states_t system_state = SYSTEM_STATE_IDLE;

void system_controller(system_events_t event) {
    switch (system_state) {
        case SYSTEM_STATE_IDLE:
            if(event == SYSTEM_EVENT_BUTTON_CLICKED)
                system_state = SYSTEM_STATE_BLINK_SLOW; 
        break;
        
        case SYSTEM_STATE_BLINK_SLOW:
            if(event == SYSTEM_EVENT_BUTTON_HELD)
                system_state = SYSTEM_STATE_BLINK_FAST;
        break;

        case SYSTEM_STATE_BLINK_FAST:
            if(event == SYSTEM_EVENT_BUTTON_HELD)
                system_state = SYSTEM_STATE_IDLE;
            else if(event == SYSTEM_EVENT_BUTTON_CLICKED)
                system_state = SYSTEM_STATE_BLINK_SLOW;
        break;
        
    }
}