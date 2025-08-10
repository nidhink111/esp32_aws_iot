/*
 * wifi_manager.c
 *
 *  Created on: 09-Aug-2025
 *      Author: nidhi
 */


#include "wifi_manager.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "aws_iot.h"
#include "ota_manager.h"

#define WIFI_SSID "RimBochi"
#define WIFI_PASS "Not4youu"
#define MAX_RETRY 5

static const char *TAG = "WiFi_Manager";
static EventGroupHandle_t wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1
static int retry_count = 0;

int8_t wifi_app_get_rssi(void)
{
	wifi_ap_record_t wifi_data;
	ESP_ERROR_CHECK(esp_wifi_sta_get_ap_info(&wifi_data));
	return wifi_data.rssi;
}
static void wifi_watchdog_task(void *pvParameters) {
    const TickType_t check_interval = pdMS_TO_TICKS(5000); // 5 seconds
    const int max_missed_checks = 6; // ~30 seconds timeout
    int missed_checks = 0;

    while (true) {
        EventBits_t bits = xEventGroupGetBits(wifi_event_group);

        if (bits & WIFI_CONNECTED_BIT) {
            missed_checks = 0; // Reset if connected
        } else {
            missed_checks++;
            ESP_LOGW(TAG, "Wi-Fi not connected (%d/%d)", missed_checks, max_missed_checks);
        }

        if (missed_checks >= max_missed_checks) {
            ESP_LOGE(TAG, "Wi-Fi watchdog triggered! Restarting Wi-Fi...");
            esp_wifi_stop();
            esp_wifi_start();
            missed_checks = 0;
        }

        vTaskDelay(check_interval);
    }
}

static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                               int32_t event_id, void* event_data) {
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        if (retry_count < MAX_RETRY) {
            esp_wifi_connect();
            retry_count++;
            ESP_LOGI(TAG, "Retrying connection...");
        } else {
            xEventGroupSetBits(wifi_event_group, WIFI_FAIL_BIT);
        }
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));
        retry_count = 0;
        xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
        
        
        static bool aws_started = false;
            // ✅ Start AWS IoT client here
	    ESP_LOGI(TAG, "Starting AWS IoT client...");
	    if (!aws_started)
	    {
		    aws_iot_start();
		    vTaskDelay(1000 / portTICK_PERIOD_MS);
		    ota_task_start();
		    aws_started = true;
		}
	    
	    
	    
    }
}

static void wifi_task(void *pvParameters) {
    wifi_event_group = xEventGroupCreate();

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "Wi-Fi task started");

    EventBits_t bits = xEventGroupWaitBits(wifi_event_group,
                                           WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
                                           pdFALSE,
                                           pdFALSE,
                                           portMAX_DELAY);

    if (bits & WIFI_CONNECTED_BIT) {
        ESP_LOGI(TAG, "Connected to AP");
    } else if (bits & WIFI_FAIL_BIT) {
        ESP_LOGE(TAG, "Failed to connect to AP");
    }

    vTaskDelete(NULL); // Optional: delete task after connection
}

void wifi_init(void) {
    xTaskCreate(wifi_task, "wifi_task", 4096, NULL, 5, NULL);
    xTaskCreate(wifi_watchdog_task, "wifi_watchdog_task", 2048, NULL, 4, NULL);
}
