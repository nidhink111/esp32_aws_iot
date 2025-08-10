/*
 * ota_manager.c
 *
 *  Created on: 10-Aug-2025
 *      Author: nidhi
 */

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_https_ota.h"
#include "esp_err.h"

#define OTA_URL "https://esp32-firmware-753561064510.s3.ap-southeast-2.amazonaws.com/udemy_esp32_app.bin"

extern const char aws_root_ca_pem_start[] asm("_binary_aws_root_ca_pem_start");

static const char *TAG = "OTA";

void ota_update_task(void *pvParameter)
{
    ESP_LOGI(TAG, "Starting OTA update from: %s", OTA_URL);

    esp_http_client_config_t http_config = {
        .url = OTA_URL,
        .cert_pem = aws_root_ca_pem_start,
        .timeout_ms = 5000,
        .keep_alive_enable = true,
    };
    
    esp_https_ota_config_t ota_config = {
    .http_config = &http_config,
    };

    esp_err_t ret = esp_https_ota(&ota_config);
    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "OTA update successful. Rebooting...");
        esp_restart();
    } else {
        ESP_LOGE(TAG, "OTA update failed: %s", esp_err_to_name(ret));
    }

    vTaskDelete(NULL);
}

void ota_task_start(void)
{
    xTaskCreate(&ota_update_task, "ota_update_task", 8192, NULL, 5, NULL);
}