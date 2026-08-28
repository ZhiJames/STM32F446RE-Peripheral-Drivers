/*
 * STM32F446xx_I2C_Driver.c
 *
 *  Created on: Jun 7, 2026
 *      Author: zhilinshaolu
 */

#include "STM32F446xx_I2C_Driver.h"

static void Generate_I2CStartCondition(I2C_RegDef_t *pI2Cx);
static void Generate_I2CStopCondition(I2C_RegDef_t *pI2Cx);
static uint8_t I2C_GenerateFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagType);
static void ReadRegisters(I2C_RegDef_t *pI2Cx);


uint16_t arrayAHBpre[8] = {2, 4, 8, 16, 64, 128, 256, 512};
uint8_t arrayAPB1pre[4] = {2, 4, 8, 16};

//helper function to Generate the Start Condition for I2C peripheral
static void Generate_I2CStartCondition(I2C_RegDef_t *pI2Cx){
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}

static void Generate_I2CStopCondition(I2C_RegDef_t *pI2Cx){
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

//helper function to figure out the current flag status
static uint8_t  I2C_GenerateFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagType){
	if(pI2Cx->SR1 & FlagType){
		return FLAG_SET;
	}
	return FLAG_RESET;
}

//helper function to read the SR1 and SR2 register
static void ReadRegisters(I2C_RegDef_t *pI2Cx){
	uint32_t read = pI2Cx->SR1;
	read = pI2Cx->SR2;
	(void)read;
}


//helper function to get PLL value
uint32_t RCC_GetPLLOutputClock(void){
	return 0;
}

//helper function to get current pclk1 clock
uint32_t RCC_GetPCLK1Value(void){
	uint32_t pclk1, sysmclk, AHBpre;
	uint8_t clock_src, temp, APB1pre;

	clock_src = (RCC->CFGR >> 2) & 0x3;

	if(clock_src == 0x0){
		sysmclk = 16000000U;
	}
	else if(clock_src == 0x1){
		sysmclk = 8000000U;
	}
	else if(clock_src == 2){
		sysmclk = RCC_GetPLLOutputClock();
	}

	temp = (RCC->CFGR >> 4) & 0xF;

	if(temp < 8){
		AHBpre = 1;
	}
	else{
		AHBpre = arrayAHBpre[temp - 8];
	}

	temp = (RCC->CFGR >> 10) & 0x7;

	if(temp < 4){
		APB1pre = 1;
	}
	else{
		APB1pre = arrayAPB1pre[temp - 4];
	}

	pclk1 = (sysmclk / AHBpre) / APB1pre;


	return pclk1;
}

/*************************************************************
 * @fn          - I2C_PeriClockControl
 *
 * @brief       - enable or disable the i2c peripheral clock
 *
 * @param[in]   - I2C_RegDef_t *pI2Cx
 * @param[in]   - uint8_t EnoDi
 *
 * @return      - void
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnoDi){
	if(EnoDi == ENABLE){
		if(pI2Cx == I2C1){
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2){
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3){
			I2C3_PCLK_EN();
		}
	}else{
		if(pI2Cx == I2C1){
			I2C1_PCLK_DI();
		}
		else if(pI2Cx == I2C2){
			I2C2_PCLK_DI();
		}
		else if(pI2Cx == I2C3){
			I2C3_PCLK_DI();
		}
	}
}

/*************************************************************
 * @fn          - function_name
 *
 * @brief       - brief
 *
 * @param[in]   - param1
 * @param[in]   - param2
 * @param[in]   - param3
 *
 * @return      - return_value
 *
 * @Note        - note
 *
 */
void I2C_Init(I2C_Handle_t *pI2CHandle){
	uint32_t tempreg = 0;

	//Acknowledge control bit
	tempreg |= pI2CHandle->I2C_Config.I2C_ACKControl << 10;
	pI2CHandle->pI2Cx->CR1 = tempreg;

	//Configure the FREQ field in CR2
	tempreg = 0;
	tempreg |= RCC_GetPCLK1Value() / 1000000U;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0X3F);

	//Configure the device own address
	tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddr << 1;
	tempreg |= 1 << 14;
	pI2CHandle->pI2Cx->OAR1 = tempreg;

	//CCR calculations
	uint16_t CCRValue = 0;
	tempreg = 0;

	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCLSPEED_SM){
		CCRValue = RCC_GetPCLK1Value() / (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		tempreg |= (CCRValue & 0xFFF);
	}
	else{
		tempreg |= (1 << 15);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2){
			CCRValue = RCC_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		else{
			CCRValue = RCC_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		tempreg |= (CCRValue & 0xFFF);
	}
	pI2CHandle->pI2Cx->CCR = tempreg;
}

/*************************************************************
 * @fn          - function_name
 *
 * @brief       - brief
 *
 * @param[in]   - param1
 * @param[in]   - param2
 * @param[in]   - param3
 *
 * @return      - return_value
 *
 * @Note        - note
 *
 */
void MasterSendData(I2C_Handle_t *pI2CHandle, uint32_t *pTxBuffer, uint32_t len, uint8_t slaveAddr){
	uint32_t tempreg = 0;
	//Generate the start condition (S)
	Generate_I2CStartCondition(pI2CHandle->pI2Cx);

	//Confirm the start start generation is complete (EV5)
	while(!(I2C_GenerateFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB))){}

	//Send the slave addr with the read/write bit
	tempreg = slaveAddr << 1;
	tempreg &= ~(1 << 0);
	pI2CHandle->pI2Cx->DR = tempreg;

	//checking the ADDR flag status (EV6)
	while(!(I2C_GenerateFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR))){}

	//read SR1 register to clear the ADDR bit
	ReadRegisters(pI2CHandle->pI2Cx);

	//Send data to slave
	while(len > 0){
		while(!(I2C_GenerateFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE))){} //wait until txe set
		pI2CHandle->pI2Cx->DR = *pTxBuffer;
		pTxBuffer++;
		len--;
	}

	//wait until both TXE and BTF are set (EV8_2)
	while(!(I2C_GenerateFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE))){}
	while(!(I2C_GenerateFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF))){}

	//Generate the stop condition (P)
	Generate_I2CStopCondition(pI2CHandle->pI2Cx);

	//commit check
}




