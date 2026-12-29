/*
 * settings.c
 *
 *  Created on: 19 Dec 2026
 *      Author: monish
 */

#include "settings.h"

#define LOCK_TIMEOUT_MS 10U

static SemaphoreHandle_t settings_mutex;
static settings_t settings;

const uint32_t blink_periods[TOTAL_BLINK_MODES] = { 1500U, 1000U, 500U, 500U };

static void lock(void)
{
	BaseType_t ok = xSemaphoreTake(settings_mutex, LOCK_TIMEOUT_MS);
	configASSERT(ok == pdTRUE);
}

static void unlock(void)
{
	xSemaphoreGive(settings_mutex);
}

void settings_init(void)
{
	settings_mutex = xSemaphoreCreateMutex();
	configASSERT(settings_mutex != NULL);
	settings.blink_mode = BLINK_MEDIUM;
	settings.blink_period = blink_periods[settings.blink_mode];
}

int32_t change_speed(void)
{
	lock();
	settings.blink_mode = (blink_mode_t)((settings.blink_mode + 1) % TOTAL_BLINK_MODES);
	settings.blink_period = blink_periods[settings.blink_mode];
	unlock();
	return settings.blink_period;
}

void get_settings(settings_t *out)
{
	lock();
	*out = settings;
	unlock();
}
