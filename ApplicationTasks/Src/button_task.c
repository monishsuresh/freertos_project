/*
 * button_task.c
 *
 *  Created on: 18 Dec 2026
 *      Author: monish
 */

#include "button_task.h"
#include <stdio.h>
#include "stm32f4xx.h"
#include "task.h"
#include "semphr.h"
#include "user_button.h"
#include "comm.h"
#include "settings.h"

#define BUTTON_STACK_SIZE	configMINIMAL_STACK_SIZE

static SemaphoreHandle_t button_sem;

void EXTI15_10_IRQHandler(void)
{
	if (EXTI->PR & EXTI_PR_PR13)	// check if pending register bit for line 13 is set (trigger request active)
	{
		EXTI->PR = EXTI_PR_PR13;	// clear pending register bit by programming one to it

		BaseType_t woken = pdFALSE;
		xSemaphoreGiveFromISR(button_sem, &woken);
		portYIELD_FROM_ISR(woken);
	}
}

static void ButtonTask(void *param)
{
	(void) param;

	uint32_t count = 0;
	uint32_t blink_period = 0;
	char line[40];

	while (1)
	{
		xSemaphoreTake(button_sem, portMAX_DELAY);
		blink_period = change_speed();

		count++;
		snprintf(line, sizeof line, "\r\nLED blink period (ms): %lu\r\n",
				blink_period);
		comm_print(line);
	}
}

void button_task_start(UBaseType_t priority)
{
	button_sem = xSemaphoreCreateBinary();
	configASSERT(button_sem != NULL);

	button_init();

	BaseType_t task_create = xTaskCreate(ButtonTask, "Button Task", BUTTON_STACK_SIZE, NULL, priority, NULL);
	configASSERT(task_create == pdPASS);
}
