/*
 * settings.h
 *
 *  Created on: 19 Dec 2026
 *      Author: monish
 */

#ifndef INC_SETTINGS_H_
#define INC_SETTINGS_H_

#include "FreeRTOS.h"
#include "semphr.h"

typedef enum {
	BLINK_SLOW = 0,
	BLINK_MEDIUM,
	BLINK_FAST,
	BLINK_OFF,
	TOTAL_BLINK_MODES
} blink_mode_t;

typedef struct {
	blink_mode_t blink_mode;
	int32_t blink_period;
} settings_t;

void settings_init(void);
void get_settings(settings_t *out);
int32_t change_speed(void);

#endif /* INC_SETTINGS_H_ */
