/*
 * uart.c
 *
 *  Created on: 26 Nov 2026
 *      Author: monish
 */

#include "uart.h"
#include "stm32f4xx.h"

// usart 2 pins: rx- PA3, tx- PA2

#define CLK_HZ	16000000UL

#define UART_PORT		GPIOA
#define UART_PIN_RX		3U
#define UART_PIN_TX		2U

#define UART_IRQ_PRIO	6U

void uart_init(uint32_t baud)
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // enable gpio A port clock
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;	// enable usart2 clock

	// set PA3 to alternate function mode
	GPIOA->MODER &= ~(3 << (UART_PIN_RX * 2));
	GPIOA->MODER |= 2 << (UART_PIN_RX * 2);

	// set PA2 to alternate function mode
	GPIOA->MODER &= ~(3 << (UART_PIN_TX * 2));
	GPIOA->MODER |= 2 << (UART_PIN_TX * 2);

	// set alternate function to USART
	GPIOA->AFR[0] &= ~(0xF << 8);	// pa2
	GPIOA->AFR[0] |= 7 << 8;

	GPIOA->AFR[0] &= ~(0xF << 12);  // pa3
	GPIOA->AFR[0] |= 7 << 12;

	// configure usart
	USART2->CR1 = 0;

	// setting baud rate
	uint32_t usartdiv;
	uint32_t mantissa;
	uint32_t fraction;
	usartdiv = (CLK_HZ + (baud / 2)) / baud;
	mantissa = usartdiv / 16;
	fraction = usartdiv % 16;
	USART2->BRR = (mantissa << 4) | fraction;

	USART2->CR1 = USART_CR1_TE | USART_CR1_UE | USART_CR1_RE;
}

void uart_write(const char *buf, size_t len)
{
	for (size_t i = 0; i < len; i++)
	{
		while (!(USART2->SR & USART_SR_TXE));
		USART2->DR = (uint8_t)buf[i];
	}
}

void uart_rx_interrupt_enable(void)
{
	USART2->CR1 |= USART_CR1_RXNEIE;

	NVIC_SetPriority(USART2_IRQn, UART_IRQ_PRIO);
	NVIC_EnableIRQ(USART2_IRQn);
}
