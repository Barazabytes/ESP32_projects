#include <stdio.h>
#include "system_controller.h"
#include "button_service.h"
#include "led_service.h"

void app_main(void) {
    button_service_init();
    led_service_init();
    system_controller();
}
