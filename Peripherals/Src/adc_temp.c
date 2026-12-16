/*
 * adc_temp.c
 *
 *  Created on: 2 Dec 2026
 *      Author: monish
 */


#include "adc_temp.h"
#include "stm32f4xx.h"

// temperature sensor calibration values memory addresses
#define TS_CAL1_ADDR ((uint16_t *)0x1FFF7A2C);
#define TS_CAL2_ADDR ((uint16_t *)0x1FFF7A2E);

// Configure ADC1_IN18
void adc_init(void)
{
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;	// enable APB2 clock for ADC1

	ADC->CCR |= ADC_CCR_TSVREFE;	// enable temperature sensor
	ADC1->CR1 = 0U;	// reset control register; set resolution to 12 bit (RES[1:0] set to 00)
	ADC1->SMPR1 &= ~(0x7 << 24);
	ADC1->SMPR1 |= 0x7 << 24;	// set channel 18 sampling time to 480 cycles

	ADC1->SQR1 &= ~ADC_SQR1_L;	// set 1 conversion in channel conversion sequence
	ADC1->SQR3 &= ~ADC_SQR3_SQ1;
	ADC1->SQR3 |= (18U << ADC_SQR3_SQ1_Pos);	// set channel 18 as first conversion

	ADC1->CR2 = 0U;
	ADC1->CR2 |= ADC_CR2_ADON;	// switch on adc converter
}

uint16_t temp_read_raw(void)
{
	ADC1->CR2 |= ADC_CR2_SWSTART;	// start conversion
	while ((ADC1->SR & ADC_SR_EOC) == 0) {}	// wait until end of conversion
	return (uint16_t)(ADC1->DR);
}

float read_temp_c()
{
	uint16_t raw_temp = temp_read_raw();
	uint16_t cal1 = *TS_CAL1_ADDR;
	uint16_t cal2 = *TS_CAL2_ADDR;

	// a
//	float temperature = 3000 + ((int32_t)raw_temp - cal1) * 8000 / ((int32_t)cal2 - cal1);
	float temperature = ((float)((int32_t)raw_temp - (int32_t)cal1) * 80.0f) / ((float)cal2 - (float)cal1) + 30.0f;

	return temperature;
}
