/*
 * STM32F446xx_GPIO_Driver.c
 *
 *  Created on: May 26, 2026
 *      Author: zhilinshaolu
 */

#include <sys/_stdint.h>
#include <STM32F446xx_GPIO_Driver.h>

/*
 * GPIO clock control
 */
/***************************************************************
 *  @Function:			GPIO_PeriClockControl
 *
 *  @Brief:				To enable or disable the peripheral clock for the given GPIO port
 *
 *  @param[*pGPIOx]:	Base address of the GPIO peripheral
 *  @param[ENorDI]:		Enable or Disable macros
 *
 *  @return:			None
 *
 *  Note:
 *
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == GPIOB){
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == GPIOC){
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == GPIOD){
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == GPIOE){
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == GPIOF){
			GPIOF_PCLK_EN();
		}
		else if(pGPIOx == GPIOG){
			GPIOG_PCLK_EN();
		}
		else if(pGPIOx == GPIOH){
			GPIOH_PCLK_EN();
		}
	}
	else{
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx == GPIOB){
			GPIOB_PCLK_DI();
		}
		else if(pGPIOx == GPIOC){
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx == GPIOD){
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx == GPIOE){
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx == GPIOF){
			GPIOF_PCLK_DI();
		}
		else if(pGPIOx == GPIOG){
			GPIOG_PCLK_DI();
		}
		else if(pGPIOx == GPIOH){
			GPIOH_PCLK_DI();
		}
	}
}

/*
 * GPIO Init & De-init
 */

/***************************************************************
 *  @Function:				GPIO_Init
 *
 *  @Brief:					Initialize the GPIO port
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *
 *  @return:				None
 *
 *  Note:
 *
 */
void GPIO_Init(GPIO_handle_t *pGPIOHandle){
	uint32_t temp = 0; //temperate register

	//configure mode of the GPIO pin
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG){
		temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNum));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum); //clearing
		pGPIOHandle->pGPIOx->MODER |= temp;
	}
	else{
		//interrupt feature for later
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT){
			//1. configure the FTSR
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
			//Clearing the corresponding RTSR bit
			EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT){
			//1. configure the RTSR
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
			//Clearing the corresponding RTSR bit
			EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT){
			//1. configure the RFTSR
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
		}

		//2. configure the GPIO port selection in SYSCFG_EXTIR
		uint8_t EXTICR_idx = pGPIOHandle->GPIO_PinConfig.GPIO_PinNum / 4;
		uint8_t EXTI_idx = pGPIOHandle->GPIO_PinConfig.GPIO_PinNum % 4;
		uint8_t GPIOPortCode = GPIO_BASEADDR_TO_PORTCODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[EXTICR_idx] = (GPIOPortCode << (EXTI_idx * 4));

		//3. enable the EXTI interrupt delivery using IMR(interrupt mask register)
		EXTI->IMR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
	}

	temp = 0;
	//configure the speed
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNum));
	pGPIOHandle->pGPIOx->OSPEEDER &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum); //clearing
	pGPIOHandle->pGPIOx->OSPEEDER |= temp;

	temp = 0;
	//configure pupd settings
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNum));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum); //clearing
	pGPIOHandle->pGPIOx->PUPDR |= temp;

	temp = 0;
	//configure the output type
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum);
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNum); //clearing
	pGPIOHandle->pGPIOx->OTYPER |= temp;

	temp = 0;
	//configure alternate functionality
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALT){
		//configure the alt function register
		uint8_t RegNum, PinNum;

		RegNum = pGPIOHandle->GPIO_PinConfig.GPIO_PinNum / 8;
		PinNum = pGPIOHandle->GPIO_PinConfig.GPIO_PinNum % 8;

		pGPIOHandle->pGPIOx->AFR[RegNum] &= ~(0xF * PinNum); //clearing
		pGPIOHandle->pGPIOx->AFR[RegNum] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFuncMode << (4 * PinNum));
	}
}

/***************************************************************
 *  @Function:				GPIO_DeInit
 *
 *  @Brief:					De-initialize the target GPIOx port
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *
 *  @return:				None
 *
 *  Note:
 *
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){
	if(pGPIOx == GPIOA){
		GPIOA_REG_RESET();
	}
	else if(pGPIOx == GPIOB){
		GPIOB_REG_RESET();
	}
	else if(pGPIOx == GPIOC){
		GPIOC_REG_RESET();
	}
	else if(pGPIOx == GPIOD){
		GPIOD_REG_RESET();
	}
	else if(pGPIOx == GPIOE){
		GPIOE_REG_RESET();
	}
	else if(pGPIOx == GPIOF){
		GPIOF_REG_RESET();
	}
	else if(pGPIOx == GPIOG){
		GPIOG_REG_RESET();
	}
	else if(pGPIOx == GPIOH){
		GPIOH_REG_RESET();
	}
}

/*
 * GPIO read and write
 */
/***************************************************************
 *  @Function:				GPIO_ReadFromInputPin
 *
 *  @Brief:					Read the bit position of the target GPIO input pin
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *  @param[PinNumber]		The target Pin number
 *
 *  @return:				0 or 1
 *
 *  Note:					Use the input data register (IDR)
 *  						Left shift the target pin value to position 0 then read the LSB
 *
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	uint8_t InValue;
	InValue = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return InValue;
}

/***************************************************************
 *  @Function:				GPIO_ReadFromInputPort
 *
 *  @Brief:					Read the bit position of the target GPIO input pin
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *  @param[PinNumber]		The target Pin number
 *
 *  @return:				0 or 1
 *
 *  Note:					Use the input data register (IDR)
 *  						Read the whole port
 *
 */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){
	uint16_t InPortValue;
	InPortValue = (uint16_t)pGPIOx->IDR;
	return InPortValue;
}

/***************************************************************
 *  @Function:				GPIO_WriteToOuputPin
 *
 *  @Brief:					Write the value to the target bit position
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *  @param[PinNumber]		The target Pin number
 *  @param[value]			The value about to insert
 *
 *  @return:				None
 *
 *  Note:					Use the output data register (ODR)
 *
 *
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value){
	if(value == GPIO_PIN_SET){
		//write 1 to the target pin position
		pGPIOx->ODR |= (1 << PinNumber);
	}
	else{
		//write 0 to the target pin
		pGPIOx->ODR &= ~(1 << PinNumber);
	}
}

/***************************************************************
 *  @Function:				GPIO_WriteToOuputPort
 *
 *  @Brief:					Write the value to the whole Output GPIO port
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *  @param[value]			The value about to insert (unsigned 16)
 *
 *  @return:				None
 *
 *  Note:					Use the output data register (ODR)
 *
 */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value){
	pGPIOx->ODR = value; //using direct assignment
}

/***************************************************************
 *  @Function:				GPIO_ToggleOutputPin
 *
 *  @Brief:					Toggle the target pin value
 *
 *  @param[pGPIOHandle]		The address of the target GPIO port
 *  @param[PinNumber]		The target pin
 *
 *  @return:				None
 *
 *  Note:
 *
 */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	pGPIOx->ODR ^= (1 << PinNumber);
}

/*
 * GPIO Interrupt Request Configuration & ISR handling
 */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t ENorDI){
	if(ENorDI == ENABLE){
		if(IRQNumber <= 31){
			*NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 32 && IRQNumber < 64){
			*NVIC_ISER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ISER2 |= (1 << (IRQNumber % 64));
		}
	}
	else{
		if(IRQNumber <= 31){
			*NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber > 32 && IRQNumber < 64){
			*NVIC_ICER1 |= (1 << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96){
			*NVIC_ICER2 |= (1 << (IRQNumber % 64));
		}
	}
}

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority){
	//1.find the IPR register
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	uint8_t shifted = (8 * iprx_section) + (8 - NUM_PRIO_BITS_IMPLEMENTED); //Only the upper 4 bits are implemented
	*(NVIC_PR_BASE_ADDR + (4 * iprx)) |= (IRQPriority << (shifted));
}

void GPIO_IRQHandling(uint8_t PinNumber){
	//clear the exti pr register corresponding to the pinNumber
	if(EXTI->PR & (1 << PinNumber)){
		//clear
		EXTI->PR |= (1 << PinNumber);
	}
}
