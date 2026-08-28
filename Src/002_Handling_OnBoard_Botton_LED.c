/*
 * 002_Handling_OnBoard_Botton_LED.c
 *
 *  Created on: May 28, 2026
 *      Author: zhilinshaolu
 */

#include "STM32F446xx.h"

/*
 *  Delay helper function
 */
void Delay(void){
	for(uint32_t i = 0; i < 500000/2; i++);
}

int main(void){
	uint8_t value;
	GPIO_handle_t GPIO_LED;
	GPIO_handle_t GPIO_Button;

	//read from the button
	GPIO_Button.pGPIOx = GPIOC;
	GPIO_Button.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_13;
	GPIO_Button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIO_Button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	GPIO_Button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	//enable the GPIOC clock and initialize it
	GPIO_PeriClockControl(GPIOC, ENABLE);
	GPIO_Init(&GPIO_Button);

	//LED configuration
	GPIO_LED.pGPIOx = GPIOA;
	GPIO_LED.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_5;
	GPIO_LED.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIO_LED.GPIO_PinConfig.GPIO_PinSpeed = GPIO_OP_SPEED_F;
	GPIO_LED.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP; //Push Pull
	//GPIO_LED.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD; //Open Drain
	GPIO_LED.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	//enable GPIOA and initialize it
	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_Init(&GPIO_LED);

	while(1){
		value = GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13);
		if(value == DISABLE){
			Delay();
			GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
		}
	}

	return 0;

}
