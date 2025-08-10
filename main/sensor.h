/*
 * sensor.h
 *
 *  Created on: 09-Aug-2025
 *      Author: nidhi
 */

#ifndef MAIN_SENSOR_H_
#define MAIN_SENSOR_H_

#include "wifi_manager.h"
#include <stdio.h>
#include "driver/uart.h"
#include "driver/gpio.h"
#include "modbus_crc.h"
#include "esp_log.h"
#include "freertos/queue.h"
#include "nvs_flash.h"
#include "gpio_manager.h"

			
#define UART_PORT_NUM      		UART_NUM_1
#define UART_TX_PIN        		23
#define UART_RX_PIN        		22
//#define RS485_DIR_PIN      	18
#define BUF_SIZE           		256
#define BAUD_RATE          		9600

#define DE_PIN 					19  // Driver Enable
#define RE_PIN 					18  // Receiver Enable

float 	getHumidity();
float 	getTemperature();

void uart_init();
void sensor_task_init(void);

#endif /* MAIN_SENSOR_H_ */
