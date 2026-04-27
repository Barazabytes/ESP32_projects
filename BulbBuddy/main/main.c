#include "switch_module.h"
#include "web_module.h"
#include "esp_spiffs.h"
// #include "esp_log.h"
// #include "esp_err.h"

void app_main(void) {

    web_module_init("ByteLink_6G", "miminawewe");

    switch_module_init(2);

}
