/*
 * temp_task.c
 *
 *  Created on: 16 Dec 2026
 *      Author: monish
 */

#include <stdio.h>
#include "temp_task.h"
#include "adc_temp.h"
#include "comm.h"
#include "task.h"

#define TEMP_STACK_WORDS 256
#define MEASUREMENT_PERIOD 1000

float temp;

static void TempTask(void *param)
{
	(void)param;
	TickType_t last_wake = xTaskGetTickCount();

	while(1)
	{
		temp = read_temp_c();

		xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(MEASUREMENT_PERIOD));
	}
}

void print_temp(void)
{
	char buffer[16];
	char line[40];
	float_to_string(temp, buffer);
	snprintf(line, sizeof line, "\r\nTemperature: %s\r\n", buffer);
	comm_print(line);
}

void temp_task_start(UBaseType_t priority)
{
	adc_init();

	BaseType_t task_create = xTaskCreate(TempTask, "temperature", TEMP_STACK_WORDS, NULL, priority, NULL);
	configASSERT(task_create == pdPASS);
}
