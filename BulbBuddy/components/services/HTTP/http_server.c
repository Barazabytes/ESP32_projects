/**
 * @file http_server.c
 * @author Said Baraza (barazars45@gmail.com)
 * @brief This file contains the implementation of the Web Server, and the URI handlers.
 * @version 0.1
 * @date 2026-03-31
 * 
 */

#include "esp_http_server.h"
#include "http_server.h"
#include "esp_spiffs.h"
#include "event_bus.h"
#include "esp_err.h"
#include "esp_log.h"
#include "cJSON.h"

extern QueueHandle_t send_state;

static const char *TAG = "HTTP_SERVER";



/**
 * @brief
 *      - Implementing uri Functions
 ***********************************************************************************/

// Mounting custom partition to the Flash
static void mount_storage_to_flash() {
    // The mounting
    esp_vfs_spiffs_conf_t spiffs_config = {
        .base_path = "/storage",
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = true
    };

    
    esp_err_t check = esp_vfs_spiffs_register(&spiffs_config);
        if(check != ESP_OK) {
            if(check == ESP_FAIL)
                ESP_LOGE(TAG, "Failed to mount the storage");

            if(check == ESP_ERR_NOT_FOUND)
                ESP_LOGE(TAG, "Failed to file the storage partition");

            return;
        } else
            ESP_LOGI(TAG, "Mounting was successful");

}

// Reading and sending HTML page to the Browser
static esp_err_t root_uri_function(httpd_req_t *req) {
    // mount the storage first
        mount_storage_to_flash();

    // Reading the web page
        FILE *file;
        file = fopen("/storage/page.html", "r");
            if(file == NULL) {
                ESP_LOGE(TAG, "Failed to read html page from storage/page.html");
                httpd_resp_send_500(req);   // HTTP internal Error

                return ESP_FAIL;
            }

        httpd_resp_set_type(req, "text/html");

        char buffer[1024];
        size_t bytes_read;
        
        // reading chunks of WebPage
            while((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0)
                httpd_resp_send_chunk(req, buffer, bytes_read);

        fclose(file);
            httpd_resp_send_chunk(req, NULL, 0); // Telling the page is over
        
    return ESP_OK;

}

static esp_err_t state_uri_function(httpd_req_t *req) {

char buf[256];
    int ret, remaining = req->content_len;
    ret = httpd_req_recv(req, buf, remaining);
    buf[ret] = '\0'; // Null-terminate

    // 2. Parse the JSON
    cJSON *root = cJSON_Parse(buf);
    if (root == NULL) {
        ESP_LOGI(TAG, "Nothing in the JSON");
        return ESP_FAIL;
    }

    // 3. Extract variables
    int state = 1;

    // Perform your hardware logic here
    cJSON *state_item = cJSON_GetObjectItem(root, "light_state");
    int light_state = 0;
    if (cJSON_IsNumber(state_item) && state_item->valueint != NULL) {
        light_state = state_item->valueint;
        ESP_LOGI(TAG, "Received: State %d", light_state);
    } else {
        ESP_LOGE(TAG, "Invalid or missing light_state field!");
    }
        
    cJSON *id_item = cJSON_GetObjectItem(root, "switch_id");
    int light_id = 1;
    if (cJSON_IsNumber(id_item) && id_item->valueint != NULL) {
        light_id = id_item->valueint;
        ESP_LOGI(TAG, "Received: Light %d", light_id);
    } else {
        ESP_LOGE(TAG, "Invalid or missing switch_id field!");
    }

    if(light_id == 1 && light_state == 1)
        state = 0;
    else if(light_id == 1 && light_state == 0)
        state = 1;
    // else if(light_id == 2 && light_state == 1)
    //     state = 2;
    // else if(light_id == 2 && light_state == 0)
    //     state = 3;

    xQueueSend(send_state, &state, pdMS_TO_TICKS(10));               
    
    cJSON_Delete(root);

 return ESP_OK;

}



/**
 * @brief
 *      - Implementing the URI handlers
 ***********************************************************************************/

 // Root handler 
 httpd_uri_t root_uri = {
    .uri =      "/",
    .method =   HTTP_GET,
    .handler =  root_uri_function,
    .user_ctx = NULL
 };

 // State handler
 httpd_uri_t state_uri = {
    .uri =      "/update_light",
    .method =   HTTP_POST,
    .handler =  state_uri_function,
    .user_ctx = NULL
 };  


 /**
 * @brief
 *      - Starting the Web Server
 ***********************************************************************************/

 void start_web_server() {
  // The handles and configs of a server
    httpd_handle_t server_instance = NULL;
    httpd_config_t server_config = HTTPD_DEFAULT_CONFIG();

    esp_err_t check = httpd_start(&server_instance, &server_config);
        if(check == ESP_OK) {
            ESP_LOGI(TAG, "Server Started successful");

            // registering the uri handlers
                httpd_register_uri_handler(server_instance, &root_uri);
                httpd_register_uri_handler(server_instance, &state_uri);
        } else 
            ESP_LOGE(TAG, "Failed to start Server");

}
