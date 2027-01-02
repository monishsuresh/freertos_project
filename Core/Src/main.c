#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "settings.h"
#include "led_blink_task.h"
#include "comm.h"
#include "temp_task.h"
#include "button_task.h"
#include "cli_task.h"

volatile uint8_t rx_flag;

int main(void)
{
    SCB->CPACR |= (0xFU << 20);     // enable hardware floating point unit
    __DSB(); __ISB();	// data and instruction syncronization barriers to ensure FPU initialization is complete before running further instructions

    NVIC_SetPriorityGrouping(0);	// set all interrupts to preemptive

    led_init();
    settings_init();
    comm_start(tskIDLE_PRIORITY + 2);
    temp_task_start(tskIDLE_PRIORITY + 2);
    blink_start(tskIDLE_PRIORITY + 1);
    button_task_start(tskIDLE_PRIORITY + 1);
    cli_task_start(tskIDLE_PRIORITY + 2);

    comm_print("\r\n Program start \n\r");


    vTaskStartScheduler();	// start freertos kernel

    while (1)
    {

    }
}
