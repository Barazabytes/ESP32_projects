#include "wifi_service.h"
#include "http_server.h"
#include "web_module.h"
#include "event_bus.h"

web_module_t web_module;

// extern void web_module_task();
// extern void start_web_server();


void web_module_init(char *ssid, char *password) {
    web_module.ssid     = ssid;
    web_module.password = password;

    wifi_service_init_ap(web_module.ssid, web_module.password);
    start_web_server();
    
    event_bus_init();
}