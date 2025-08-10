/*
 * gpio_manager.h
 *
 *  Created on: 08-Aug-2025
 *      Author: nidhi
 */

#ifndef MAIN_GPIO_MANAGER_H_
#define MAIN_GPIO_MANAGER_H_

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include <inttypes.h>

// Initializes GPIO and ISR
void gpio_manager_init(void);

// Task to handle GPIO events (can be started from app_main)
void gpio_manager_task(void *arg);

#endif /* MAIN_GPIO_MANAGER_H_ */
