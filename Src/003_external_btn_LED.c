/*
 * 003_external_btn_LED.c
 *
 *  Created on: May 28, 2026
 *      Author: zhilinshaolu
 */

#include "STM32F446xx.h"

void Delay(void){
	for(volatile uint32_t i = 0; i < 700000; i++);
}

int main(void){
	GPIO_handle_t External_Btn;
	GPIO_handle_t External_LED;
	uint8_t value;

	External_Btn.pGPIOx = GPIOB;
	External_Btn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	External_Btn.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_12;
	External_Btn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	External_Btn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PU;

	//enable GPIOB clock
	GPIO_PeriClockControl(GPIOB, ENABLE);
	//Initialize external botton
	GPIO_Init(&External_Btn);

	External_LED.pGPIOx = GPIOC;
	External_LED.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	External_LED.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_8;
	External_LED.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	External_LED.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	External_LED.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	//enable GPIOA clock
	GPIO_PeriClockControl(GPIOC, ENABLE);
	//Initialize external led
	GPIO_Init(&External_LED);

	while(1){
		value = GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_NO_12);

		if(value == DISABLE){
			Delay();
			GPIO_ToggleOutputPin(GPIOC, GPIO_PIN_NO_8);
		}
	}

	return 0;

}
