/*
 * comm.h
 *
 *  Created on: 1 Dec 2026
 *      Author: monish
 */

#ifndef INC_COMM_H_
#define INC_COMM_H_

#include "FreeRTOS.h"

void comm_start(UBaseType_t priority);
void comm_print(const char *str);
void float_to_string(float value, char *buffer);

#endif /* INC_COMM_H_ */
