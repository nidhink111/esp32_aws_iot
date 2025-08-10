/*
 * ota_manager.h
 *
 *  Created on: 10-Aug-2025
 *      Author: nidhi
 */

#ifndef MAIN_OTA_MANAGER_H_
#define MAIN_OTA_MANAGER_H_

#include <stdbool.h>

// Starts OTA update using URL from config
void ota_update_task(void *pvParameter);
void ota_task_start(void);

#endif /* MAIN_OTA_MANAGER_H_ */
