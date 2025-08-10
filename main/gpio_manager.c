/*
 * gpio_manager.c
 *
 *  Created on: 08-Aug-2025
 *      Author: nidhi
 */


#include "gpio_manager.h"

#define IGNITION_GPIO GPIO_NUM_4
static const char *TAG = "GPIO_MANAGER";

static QueueHandle_t gpio_evt_queue = NULL;

static void IRAM_ATTR gpio_isr_handler(void *arg) {
    uint32_t gpio_num = (uint32_t)arg;
    xQueueSendFromISR(gpio_evt_queue, &gpio_num, NULL);
}

void gpio_manager_init(void) {
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_NEGEDGE,       // Rising edge
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << IGNITION_GPIO),
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE
    };
    gpio_config(&io_conf);

    gpio_evt_queue = xQueueCreate(10, sizeof(uint32_t));
    gpio_install_isr_service(0);
    gpio_isr_handler_add(IGNITION_GPIO, gpio_isr_handler, (void *)IGNITION_GPIO);

    ESP_LOGI(TAG, "GPIO interrupt initialized on GPIO %d", IGNITION_GPIO);
}

void gpio_manager_task(void *arg) {
    uint32_t io_num;
    while (true) {
        if (xQueueReceive(gpio_evt_queue, &io_num, portMAX_DELAY)) {
            ESP_LOGI(TAG, "Ignition detected on GPIO %"PRIu32, io_num);
            // Wake system, start network, etc.
        }
    }
}