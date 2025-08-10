#include <stdio.h>
#include "driver/uart.h"
#include "driver/gpio.h"
#include "modbus_crc.h"
#include "esp_log.h"
#include "freertos/queue.h"
#include "nvs_flash.h"
#include "gpio_manager.h"
#include "wifi_manager.h"
#include "sensor.h"

//#include "config_manager.h"
#include "ota_manager.h"

#include "esp_ota_ops.h"
#include "esp_http_client.h"
#include "esp_https_ota.h"


void app_main() {
	
    uart_init();
    gpio_manager_init();
    ESP_ERROR_CHECK(nvs_flash_init());
    wifi_init();
    //sensor_task_init();
    

     // Assume Wi-Fi is already connected and config is loaded
//    if (config_manager_fetch_and_parse(CONFIG_URL)) {
//        ota_manager_start(g_system_config.ota_url);
//    }
//xTaskCreate(&ota_task, "ota_task", 8192, NULL, 5, NULL);

   // xTaskCreate(gpio_manager_task, "gpio_task", 2048, NULL, 10, NULL);
	/*send_modbus_request(0x01, 0x04, 0x0001, 0x0002);
    vTaskDelay(50 / portTICK_PERIOD_MS);
    read_response();
    vTaskDelay(1000 / portTICK_PERIOD_MS);*/
    //xTaskCreate(modbus_task, "modbus_task", 2048, NULL, 5, NULL);
        
    
}