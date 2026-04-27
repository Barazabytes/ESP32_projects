#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_http_server.h"

typedef struct {
    char *ssid;
    char *password;
} web_module_t;


// Initialize the web module with the given SSID and password
void web_module_init(char *ssid, char *password);
