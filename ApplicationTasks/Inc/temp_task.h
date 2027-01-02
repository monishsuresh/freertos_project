/*
 * temp_task.h
 *
 *  Created on: 16 Dec 2026
 *      Author: monish
 */

#ifndef INC_TEMP_TASK_H_
#define INC_TEMP_TASK_H_

#include "FreeRTOS.h"

void temp_task_start(UBaseType_t priority);
void print_temp(void);

#endif /* INC_TEMP_TASK_H_ */
