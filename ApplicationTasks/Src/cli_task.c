/*
 * cli_task.c
 *
 *  Created on: 31 Dec 2026
 *      Author: monish
 */

#include <stdio.h>
#include "cli_task.h"
#include "task.h"
#include "uart.h"
#include "stream_buffer.h"
#include "stm32f4xx.h"
#include "comm.h"
#include "temp_task.h"
#include "settings.h"
#include <string.h>

#define CLIENT_TASK_STACK_WORDS	384

StreamBufferHandle_t rx_stream_buffer;
char received_command[20];
int received_command_index = 0;

void process_entered_command()
{
	if (strcmp(received_command, "help") == 0)
	{
		comm_print("\r\n========== Command List ==========\r\n");
		comm_print("help   -	Display available commands\r\n");
		comm_print("1      -	MCU temperature\r\n");
		comm_print("2      -	Change blink mode\r\n");
		comm_print("==================================\r\n");
	}
	else if (strcmp(received_command, "1") == 0)
	{
		print_temp();
	}
	else if (strcmp(received_command, "2") == 0)
	{
		comm_print("\r\nblink speed changed\r\n");
		change_speed();
	}
	else
	{
		comm_print("\r\nUnknown command\r\n");
	}

	received_command[0] = '\0';		// reset received_command to empty string
	received_command_index = 0;
}

void process_entered_bytes(char ch)
{
	if (ch == '\r' || ch == '\n')
	{
		char line[60];
		snprintf(line, sizeof line, "\r\nEntered command: %s\r\n", received_command);
		comm_print(line);
		process_entered_command();
	}

	else
	{
		if (received_command_index < sizeof(received_command) - 1)
		{
			received_command[received_command_index] = ch;
			received_command_index++;
			received_command[received_command_index] = '\0';
		}
	}
}

static void CliTask(void *param)
{
	(void)param;
	uart_rx_interrupt_enable();
	rx_stream_buffer = xStreamBufferCreate(64, 1);	// stream buffer will hold bytes received during rx interrupts

	while (1)
	{
		uint8_t ucRxData[ 20 ];
		size_t xReceivedBytes = xStreamBufferReceive(rx_stream_buffer, ( void * ) ucRxData,
											  sizeof(ucRxData), portMAX_DELAY);

		if (xReceivedBytes > 0)
		{
			for (int i = 0; i < xReceivedBytes; i++)
			{
				char ch = (char)ucRxData[i];

				process_entered_bytes(ch);
			}
		}
	}
}

void cli_task_start(UBaseType_t priority)
{
	BaseType_t task_create = xTaskCreate(CliTask, "Cli task", CLIENT_TASK_STACK_WORDS,
											 NULL, priority, NULL);
	configASSERT(task_create == pdPASS);
}

void USART2_IRQHandler(void)
{
	if (USART2->SR & (USART_SR_RXNE | USART_SR_ORE))
	{
		uint8_t data = (uint8_t)USART2->DR;
		BaseType_t xHigherPriorityTaskWoken = pdFALSE;
		xStreamBufferSendFromISR(rx_stream_buffer, &data, 1, &xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}
}
