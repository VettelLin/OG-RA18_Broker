/*
 * u_main.c
 *
 *  Created on: Sep 3, 2021
 *      Author: abel
 */




#include "version.h"
#include "lib/l_gpio.h"
#include "lib/l_timer.h"
#include "lib/l_uart.h"
#include "lib/l_delay.h"

#include "ra18/busmsg.h"
#include "app/u_can.h"

void user_setup(void)
{

	Init_UART_Receive_IT();

//	start_delay_timer();


	printfln("start up device, system core clock frequence : %u, tick : %u ...", SystemCoreClock, HAL_GetTick());
	printfln("delay timer : psc %lu, arr %lu, cnt %lu", DELAY_TIMER->PSC, DELAY_TIMER->ARR, DELAY_TIMER->CNT);
	printfln("firmware version : %s", VERSION_STR);

	InitHeatingDock();
	init_bus_msg();


	can_config_filter(&hcan, 0x0, 0, 0, CAN_FILTERMODE_IDMASK, 0, CAN_FILTER_FIFO0);
	can_start(&hcan);
	can_activate_interrupt(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
	can_activate_error_it(&hcan);

}


void user_loop(void)
{

	process_bus_msg();

}



void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

}

//
void timer_base_user_handler(TIM_HandleTypeDef *htim)
{


}
