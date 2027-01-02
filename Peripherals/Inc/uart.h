/*
 * uart.h
 *
 *  Created on: 26 Nov 2026
 *      Author: monish
 */

#ifndef INC_UART_H_
#define INC_UART_H_
#include <stdint.h>
#include <stddef.h>

void uart_init(uint32_t baud);
void uart_write(const char *buf, size_t len);
void uart_rx_interrupt_enable(void);

#endif /* INC_UART_H_ */
