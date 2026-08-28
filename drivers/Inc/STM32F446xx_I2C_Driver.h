/*
 * STM32F446xx_I2C_Driver.h
 *
 *  Created on: Jun 7, 2026
 *      Author: zhilinshaolu
 */

#ifndef SRC_STM32F446XX_I2C_DRIVER_H_
#define SRC_STM32F446XX_I2C_DRIVER_H_

#include "STM32F446xx.h"

/*
 * I2C configuration structure
 */
typedef struct{
	uint32_t 	I2C_SCLSpeed;
	uint8_t 	I2C_DeviceAddr;
	uint8_t		I2C_ACKControl;
	uint16_t 	I2C_FMDutyCycle;
}I2C_Config_t;

typedef struct{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
}I2C_Handle_t;

/*
 * I2C SCLSpeed
 */
#define I2C_SCLSPEED_SM 		100000
#define I2C_SCLSPEED_FM			400000

/*
 * I2C Ack Control
 */
#define I2C_ACK_ENABLE			1
#define I2C_ACK_DISABLE			0

/*
 * I2C Fast mode Duty Cycle
 */
#define I2C_FM_DUTY_2			0
#define I2C_FM_DUTY_16_9		1

/*
 * I2C status Flag Definitions
 */
#define I2C_FLAG_SB				(1 << I2C_SR1_SB)
#define I2C_FLAG_ADDR			(1 << I2C_SR1_ADDR)
#define I2C_FLAG_BTF			(1 << I2C_SR1_BTF)
#define I2C_FLAG_STOPF			(1 << I2C_SR1_STOPF)
#define I2C_FLAG_RXNE			(1 << I2C_SR1_RxNE)
#define I2C_FLAG_TXE			(1 << I2C_SR1_TxE)
#define I2C_FLAG_BERR			(1 << I2C_SR1_BERR)
#define I2C_FLAG_ARLO			(1 << I2C_SR1_ARLO)
#define I2C_FLAG_AF				(1 << I2C_SR1_AF)
#define I2C_FLAG_OVR			(1 << I2C_SR1_OVR)
#define I2C_FLAG_TIMEOUT		(1 << I2C_SR1_TIMEOUT)

//other macros
#define FLAG_SET 				1
#define FLAG_RESET				0


/******************************************************************************
 *                              APIs supported by this driver
 *            For more information about the APIs check the function definitions
 ******************************************************************************/
/*
 * Peripheral Clock setup
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnoDi);

/*
 * Peripheral Initialization and de-initialization
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

/*
 * Data Send and Receive
 */
void MasterSendData(I2C_Handle_t *pI2CHandle, uint32_t *pTxBuffer, uint32_t len, uint8_t slaveAddr);

/*
 * IQR Configuration and ISR handling
 */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void I2C_IQRPriorityConfig(uint8_t IRQNumber, uint32_t IQRPriority);

/*
 * Other Peripheral Control APIs
 */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);
uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);

/*
 * Application callback
 */
void I2C_ApplicationEventCallBack(I2C_Handle_t *pI2CHandle, uint8_t AppEv);

#endif /* SRC_STM32F446XX_I2C_DRIVER_H_ */
