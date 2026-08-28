/*
 * STM32F446xx_GPIO_Driver.h
 *
 *  Created on: May 26, 2026
 *      Author: zhilinshaolu
 */

#ifndef INC_STM32F446XX_GPIO_DRIVER_H_
#define INC_STM32F446XX_GPIO_DRIVER_H_

#include "STM32F446xx.h"

typedef struct{
	uint8_t GPIO_PinNum;			/*!<@GPIO_PIN_NUMBERS */
	uint8_t GPIO_PinMode;			/*!<Possible pin modes from @GPIO_PIN_MODES */
	uint8_t GPIO_PinSpeed;			/*!<Possible types of speed from @GPIO_SPEEDS */
	uint8_t	GPIO_PinOPType;			/*!<Possible output types from @GPIO_OUTPUT_TYPES */
	uint8_t	GPIO_PinPuPdControl;	/*!<Pullup & pulldown macros from @GPIO_PUPD */
	uint8_t GPIO_PinAltFuncMode;
}GPIO_PinConfig_t;

typedef struct{
	GPIO_RegDef_t *pGPIOx;				/* This holds the base address of the GPIO port to which the pin belongs*/
	GPIO_PinConfig_t GPIO_PinConfig;	/* This holds GPIO pin configuration setting */
}GPIO_handle_t;

/*
 * @GPIO_PIN_NUMBERS
 * GPIO Pin Numbers
 */
#define GPIO_PIN_NO_0				0
#define GPIO_PIN_NO_1				1
#define GPIO_PIN_NO_2				2
#define GPIO_PIN_NO_3				3
#define GPIO_PIN_NO_4				4
#define GPIO_PIN_NO_5				5
#define GPIO_PIN_NO_6				6
#define GPIO_PIN_NO_7				7
#define GPIO_PIN_NO_8				8
#define GPIO_PIN_NO_9				9
#define GPIO_PIN_NO_10				10
#define GPIO_PIN_NO_11				11
#define GPIO_PIN_NO_12				12
#define GPIO_PIN_NO_13				13
#define GPIO_PIN_NO_14				14
#define GPIO_PIN_NO_15				15


/*
 * @GPIO_PIN_MODES
 * GPIO possible modes
 */
#define GPIO_MODE_IN 				0
#define GPIO_MODE_OUT				1
#define GPIO_MODE_ALT				2
#define GPIO_MODE_ANALOG			3
#define GPIO_MODE_IT_FT				4 //falling edge interrupt
#define GPIO_MODE_IT_RT				5 //rising edge interrupt
#define GPIO_MODE_IT_RFT			6 //rising and falling edge interrupt

/*
 * @GPIO_OUTPUT_TYPES
 * GPIO possible output types
 */
#define GPIO_OP_TYPE_PP				0 //output type push-pull
#define GPIO_OP_TYPE_OD				1 //output type open drain

/*
 * @GPIO_SPEEDS
 * GPIO output speed
 */
#define GPIO_OP_SPEED_L				0 //low speed
#define GPIO_OP_SPEED_M				1 //median speed
#define GPIO_OP_SPEED_F				2 //fast speed
#define GPIO_OP_SPEED_H				3 //high speed

/*
 * @GPIO_PUPD
 * GPIO pull up and pull down configuration macros
 */
#define GPIO_NO_PUPD				0 //no pull-up/pull-down
#define GPIO_PU						1 //pull up
#define GPIO_PD						2 //pull down


/*************************************************************************
 * 				API prototypes for GPIO driver
 ************************************************************************/

/*
 * GPIO clock control
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t ENorDI);

/*
 * GPIO Init & De-init
 */
void GPIO_Init(GPIO_handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/*
 * GPIO read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

/*
 * GPIO Interrupt Request Configuration & ISR handling
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t ENorDI);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);

#endif /* INC_STM32F446XX_GPIO_DRIVER_H_ */
