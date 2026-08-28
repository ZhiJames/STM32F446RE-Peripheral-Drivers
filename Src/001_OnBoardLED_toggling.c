/*
 * 001_OnBoardLED_toggling.c
 *
 *  Created on: May 28, 2026
 *      Author: zhilinshaolu
 */

#include "STM32F446xx.h"

void Delay(){

	for(uint32_t i = 0; i < 500000; i++);
}

int main(void){
	GPIO_handle_t GPIO_Led;

	GPIO_Led.pGPIOx = GPIOA;
	GPIO_Led.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_5;
	GPIO_Led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIO_Led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	//GPIO_Led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP; //Push Pull
	GPIO_Led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD; //Open Drain
	GPIO_Led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_Init(&GPIO_Led);

	while(1){
		GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
		Delay();
	}

	return 0;

}

