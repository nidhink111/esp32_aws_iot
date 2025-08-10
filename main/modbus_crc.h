/*
 * modbus_crc.h
 *
 *  Created on: 05-Aug-2025
 *      Author: nidhi
 */

#ifndef MAIN_MODBUS_CRC_H_
#define MAIN_MODBUS_CRC_H_


#include <stdint.h>

uint16_t modbus_crc16(const uint8_t *buf, uint16_t len);

#endif /* MAIN_MODBUS_CRC_H_ */
