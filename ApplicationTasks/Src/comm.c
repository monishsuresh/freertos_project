/*
 * comm.c
 *
 *  Created on: 1 Dec 2026
 *      Author: monish
 */

#include "comm.h"
#include <stdio.h>	// for sprintf
#include <string.h>	// for strlen
#include "task.h"
#include "uart.h"
#include "queue.h"

#define COMM_MSG_LEN 		64	// maximum text size stored in one message
#define COMM_QUEUE_LEN		8	// maximum number of messages that can be stored in queue
#define COMM_STACK_WORDS	256	// task stack size

typedef struct {
    uint8_t len;
    char    text[COMM_MSG_LEN];
} comm_msg_t;

static QueueHandle_t q_tx;

void CommTask(void *param)
{
	(void)param;
	comm_msg_t msg_for_tx;	// stores the message to be transmitted over uart

	while (1)
	{
		if (xQueueReceive(q_tx, &msg_for_tx, portMAX_DELAY) == pdPASS)
		{
			uart_write(msg_for_tx.text, msg_for_tx.len);
		}
	}
}

void comm_start(UBaseType_t priority)
{
	uart_init(115200);

	q_tx = xQueueCreate(COMM_QUEUE_LEN, sizeof(comm_msg_t));
	configASSERT(q_tx != NULL);

	BaseType_t task_create = xTaskCreate(CommTask, "Comm Task", COMM_STACK_WORDS,
										NULL, priority, NULL);
	configASSERT(task_create == pdPASS);
}

void comm_print(const char *str)
{
	comm_msg_t msg;

	msg.len = strlen(str);

	if (msg.len >= sizeof(msg.text))
	{
		msg.len = sizeof(msg.text - 1);
	}

	memcpy(msg.text, str, msg.len);

	xQueueSend(q_tx, &msg, 0);
}

void float_to_string(float value, char *buffer)
{
    int scaled = (int)(value * 100.0f);
    int whole = scaled / 100;
    int decimal = scaled % 100;

    if (decimal < 0)
        decimal = -decimal;

    sprintf(buffer, "%d.%02d", whole, decimal);
}
