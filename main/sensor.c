/*
 * sensor.c
 *
 *  Created on: 10-Aug-2025
 *      Author: nidhi
 */
 
#include "sensor.h"

static const char *TAG = "uart_events";

float temperature =0;
float humidity =0;

float getTemperature() {return temperature;}
float getHumidity() {return humidity;}

void uart_init()
{
    uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };
    uart_driver_install(UART_PORT_NUM, BUF_SIZE, BUF_SIZE, 0, NULL, 0);
    uart_param_config(UART_PORT_NUM, &uart_config);
    uart_set_pin(UART_PORT_NUM, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    gpio_set_direction(DE_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(RE_PIN, GPIO_MODE_OUTPUT);
}

void send_modbus_request(uint8_t slave_addr,uint8_t func_code, uint16_t reg_addr, uint16_t num_regs) {
    uint8_t request[8];
    request[0] = slave_addr;
    request[1] = func_code; // Read Holding Registers
    request[2] = reg_addr >> 8;
    request[3] = reg_addr & 0xFF;
    request[4] = num_regs >> 8;
    request[5] = num_regs & 0xFF;
    uint16_t crc = modbus_crc16(request, 6);
    request[6] = crc & 0xFF;
    request[7] = crc >> 8;

ESP_LOGI(TAG, "Sent request: ");
for (int i = 0; i < 8; i++) {
    printf("%02X ", request[i]);
}
printf("\n");
    gpio_set_level(DE_PIN, 1); // Enable transmit
    gpio_set_level(RE_PIN, 1); // Enable transmit
    uart_write_bytes(UART_PORT_NUM, (const char *)request, 8);
    uart_wait_tx_done(UART_PORT_NUM, 100 / portTICK_PERIOD_MS);
    gpio_set_level(DE_PIN, 0); // Enable receive
    gpio_set_level(RE_PIN, 0); // Enable receive
}

void read_response() {
    uint8_t response[BUF_SIZE];
   // uart_flush(UART_PORT_NUM);
    int len = uart_read_bytes(UART_PORT_NUM, response, BUF_SIZE, 200 / portTICK_PERIOD_MS);
    if (len > 0) {
        printf("Received %d bytes:\n", len);
        for (int i = 0; i < len; i++) {
            printf("%02X ", response[i]);
        }
        printf("\n");
        uint16_t temp_raw = (response[3] << 8) | response[4];
		uint16_t hum_raw  = (response[5] << 8) | response[6];

		temperature = temp_raw / 100.0;
		humidity    = hum_raw / 100.0;
		printf("Tem =%.2f , Hum = %.2f \n",temperature , humidity);
    } else {
        printf("No response received.\n");
    }
}

void modbus_task(void *pvParameters) {


    while (1) {
		
		send_modbus_request(0x01, 0x04, 0x0001, 0x0002);
        vTaskDelay(50 / portTICK_PERIOD_MS);
        read_response();
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void sensor_task_init(void)
{
	 xTaskCreate(modbus_task, "modbus_task", 2048, NULL, 5, NULL);
}