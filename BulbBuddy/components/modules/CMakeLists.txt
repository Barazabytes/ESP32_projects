idf_component_register(
    SRCS "switch/switch_module.c" "switch/switch_module_task.c" "web/web_module.c" 
    INCLUDE_DIRS "switch/include" "web/include"
    REQUIRES drivers core esp_http_server services json
)