/*
 * 004_GPIO_Interrupt_externalBtns.c
 *
 *  Created on: Jun 1, 2026
 *      Author: zhilinshaolu
 */

#include "STM32F446xx.h"
#include <string.h>

void delay(void){
	for(uint8_t i = 0; i < 5000000; i++);
}

int main(void){

	//Initialize two GPIO pins
	GPIO_handle_t GPIO_Bnts;
	GPIO_handle_t GPIO_LED;
	memset(&GPIO_Bnts, 0, sizeof(GPIO_Bnts));
	memset(&GPIO_LED, 0, sizeof(GPIO_LED));

	GPIO_Bnts.pGPIOx = GPIOC;
	GPIO_Bnts.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_2;
	GPIO_Bnts.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	GPIO_Bnts.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_RFT;
	GPIO_Bnts.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;


	GPIO_LED.pGPIOx = GPIOC;
	GPIO_LED.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_3;
	GPIO_LED.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	GPIO_LED.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIO_LED.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GPIO_LED.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;

	GPIO_PeriClockControl(GPIOC, ENABLE);
	GPIO_Init(&GPIO_Bnts);
	GPIO_Init(&GPIO_LED);

	//IRQ configuration
	GPIO_IRQPriorityConfig(IRQ_NUM_EXTI2, NVIC_IRQ_PRIO15);
	GPIO_IRQInterruptConfig(IRQ_NUM_EXTI2, ENABLE);

	while(1);
}

void EXTI2_IRQHandler(void){
	GPIO_IRQHandling(GPIO_PIN_NO_2);
	GPIO_ToggleOutputPin(GPIOC, GPIO_PIN_NO_3);
}

