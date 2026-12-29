/*
 * led_blink_task.c
 *
 *  Created on: 18 Nov 2026
 *      Author: monish
 */

#include "led_blink_task.h"
#include "task.h"
#include "led.h"
#include "settings.h"

#define BLINK_PERIOD	1000U
#define BLINK_STACK_WORDS	configMINIMAL_STACK_SIZE	// 128 words; minimum stack size is sufficient for led blinking

static void BlinkTask(void *param)
{
	(void)param;
	TickType_t last_wake = xTaskGetTickCount();	// starting system tick to be used for blink timing
	settings_t blink_settings;

	while (1)
	{
		get_settings(&blink_settings);
		led_toggle();
		xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(blink_settings.blink_period));
	}
}

void blink_start(UBaseType_t priority)
{
	BaseType_t task_create = xTaskCreate(BlinkTask, "blink", BLINK_STACK_WORDS,
										 NULL, priority, NULL);
	configASSERT(task_create == pdPASS);
}
