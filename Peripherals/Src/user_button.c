/*
 * user_button.c
 *
 *  Created on: 17 Dec 2026
 *      Author: monish
 */

#include "user_button.h"
#include "stm32f4xx.h"

// user button connected to PC13
#define BUTTON_PORT GPIOC
#define BUTTON_PIN 13
#define BUTTON_INT_PRIO 6	// must have less priority (greater value) than configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY; priority 0-4 is more urgent

void button_init(void)
{
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;	// enable AHB1 clock for port C
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

	BUTTON_PORT->MODER &= ~(3 << (BUTTON_PIN * 2)); 	// set pin 13 to input mode
	BUTTON_PORT->PUPDR |= (2 << (BUTTON_PIN * 2));		// pull down

	SYSCFG->EXTICR[3] &= ~(0xF << 4);
	SYSCFG->EXTICR[3] |= (2 << 4);

	if (EXTI->PR & EXTI_PR_PR13)	// check if pending register bit for line 13 is set (trigger request active)
	{
		EXTI->PR = EXTI_PR_PR13;	// clear pending register bit by programming one to it
	}
	EXTI->IMR |= EXTI_IMR_IM13;			// unmask line 13
	EXTI->RTSR |= EXTI_RTSR_TR13;		// enable rising trigger for line 13
	EXTI->FTSR &= ~(EXTI_FTSR_TR13);	// disable falling edge trigger

	NVIC_SetPriority(EXTI15_10_IRQn, BUTTON_INT_PRIO);
	NVIC_EnableIRQ(EXTI15_10_IRQn);
}
