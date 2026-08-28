/*
 * STM32F446xx.h
 *
 *  Created on: May 24, 2026
 *      Author: zhilinshaolu
 */

#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include <stdint.h>

#define __vo volatile //for volatile variables

/***************************PROCESSOR SPECIFIC DETAILS***********************************************/
/*
 * ARM CORTEX-Mx Processor NVIC ISERx Registers Base addresses
 */
#define NVIC_ISER0					((__vo uint32_t*)0xE000E100)
#define NVIC_ISER1					((__vo uint32_t*)0xE000E104)
#define NVIC_ISER2					((__vo uint32_t*)0xE000E108)
#define NVIC_ISER3					((__vo uint32_t*)0xE000E10C)

/*
 * ARM CORTEX-Mx Processor NVIC ICERx Registers Base Addresses
 */
#define NVIC_ICER0					((__vo uint32_t*)0XE000E180)
#define NVIC_ICER1					((__vo uint32_t*)0XE000E184)
#define NVIC_ICER2					((__vo uint32_t*)0XE000E188)
#define NVIC_ICER3					((__vo uint32_t*)0XE000E18C)

/*
 * ARM CORTEX-Mx Processor Priority Register Address calculation
 */
#define NVIC_PR_BASE_ADDR			((__vo uint32_t*)0xE000E400)

/*
 * ARM Co+rtex processor number of priority bits implemented
 */
#define NUM_PRIO_BITS_IMPLEMENTED		4

/***************************MCU SPECIFIC DETAILS***********************************************/

/* The very first thing we need to do is define the base addresses
 * of flash and SRAMs
 */
#define FLASH_BASEADDR				0x08000000U //the ending 'U' indicates unsigned integer
#define SRAM1_BASEADDR				0x20000000U
#define SRAM2_BASEADDR				0x2001C000U
#define ROM_BASEADDR				0x1FFF0000U
#define SRAM 						SRAM1_BASEADDR //the main SRAM is SRAM1

/*
 * Base addresses of bus domains (AHBx, APBx)
 * And the peripheral Base Address
 */
#define PERIPH_BASEADDR				0x40000000U
#define APB1PERIPH_BASEADDR			PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR 		0x40010000U
#define AHB1PERIPH_BASEADDR			0x40020000U
#define AHB2PERIPH_BASEADDR			0x50000000U

/*
 * Base addresses of all peripherals hanging on the AHB1 bus domain
 * (base address of bus domain + the offset)
 */
#define GPIOA_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR				(AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR				(AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOF_BASEADDR				(AHB1PERIPH_BASEADDR + 0x1400)
#define GPIOG_BASEADDR				(AHB1PERIPH_BASEADDR + 0x1800)
#define GPIOH_BASEADDR				(AHB1PERIPH_BASEADDR + 0x1C00)

//RCC peripheral
#define RCC_BASEADDR				(AHB1PERIPH_BASEADDR + 0x3800)

/*
 * Base address of all peripherals hanging on the APB1 bus domain
 */
#define I2C1_BASEADDR				(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR				(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR				(APB1PERIPH_BASEADDR + 0x5C00)
#define SPI2_BASEADDR				(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR				(APB1PERIPH_BASEADDR + 0x3C00)
#define USART2_BASEADDR				(APB1PERIPH_BASEADDR + 0x4400)
#define USART3_BASEADDR				(APB1PERIPH_BASEADDR + 0x4800)
#define UART4_BASEADDR				(APB1PERIPH_BASEADDR + 0x4C00)
#define UART5_BASEADDR				(APB1PERIPH_BASEADDR + 0x5000)

/*
 * Base address of all peripherals hanging on the APB2 bus domain
 */
#define SPI1_BASEADDR				(APB2PERIPH_BASEADDR + 0x3000)
#define SPI4_BASEADDR				(APB2PERIPH_BASEADDR + 0x3400)
#define USART1_BASEADDR				(APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR				(APB2PERIPH_BASEADDR + 0x1400)
#define EXTI_BASEADDR				(APB2PERIPH_BASEADDR + 0x3C00)
#define SYSCFG_BASEADDR				(APB2PERIPH_BASEADDR + 0x3800)

/******************************** Peripheral Register Structure ***************************************/
/*
 * The peripheral structure for GPIOx peripheral
 */
typedef struct{
	__vo uint32_t MODER; 		/* The GPIO port mode register */
	__vo uint32_t OTYPER; 		/* The GPIO port output type register */
	__vo uint32_t OSPEEDER; 	/* The GPIO port output speed register */
	__vo uint32_t PUPDR; 		/* The GPIO port pull-up/pull-down register */
	__vo uint32_t IDR;			/* The GPIO port input data register */
	__vo uint32_t ODR;			/* The GPIO port output data register */
	__vo uint32_t BSRR;			/* The GPIO port bit set/reset register */
	__vo uint32_t LCKR;			/* GPIO configuration lock register */
	__vo uint32_t AFR[2];		/* GPIO alternate function; AFR[0] = alternate function low register; AFR[1] = alternate function high register */
}GPIO_RegDef_t;


/*
 * The peripheral structure for RCC
 */
typedef struct{
	__vo uint32_t CR;			/*!<clock control register */
	__vo uint32_t PLLCFGR;		/*!<PLL configuration register */
	__vo uint32_t CFGR;			/*!<clock configuration register */
	__vo uint32_t CIR;			/*!<clock interrupt register */
	__vo uint32_t AHB1RSTR;		/*!<AHB1 peripheral reset register */
	__vo uint32_t AHB2RSTR;
	__vo uint32_t AHB3RSTR;
	uint32_t	  RESERVED0;
	__vo uint32_t APB1RSTR;		/*!<APB1 peripheral reset register */
	__vo uint32_t APB2RSTR;
	uint32_t	  RESERVED1[2];
	__vo uint32_t AHB1ENR;		/*!<AHB1 peripheral clock enable register */
	__vo uint32_t AHB2ENR;
	__vo uint32_t AHB3ENR;
	uint32_t	  RESERVED2;
	__vo uint32_t APB1ENR;		/*!<APB1 peripheral clock enable register*/
	__vo uint32_t APB2ENR;
	uint32_t	  RESERVED3[2];
	__vo uint32_t AHB1LPENR;	/*!<AHB1 peripheral clock enable in low power mode register */
	__vo uint32_t AHB2LPENR;
	__vo uint32_t AHB3LPENR;
	__vo uint32_t APB1LPENR;	/*!<APB1 peripheral clock enable in low power mode register */
	__vo uint32_t APB2LPENR;
	uint32_t	  RESERVED4[2];
	__vo uint32_t BDCR;			/*!<Backup domain control register */
	__vo uint32_t CSR;			/*!<clock control and status register */
	uint32_t	  RESERVED5[2];
	__vo uint32_t SSCGR;		/*!<spread spectrum clock generation register */
	__vo uint32_t PLLI2SCFGR;	/*!<PLLI2S configuration register */
	__vo uint32_t PLLSAICFGR;	/*!<PLL configuration register */
	__vo uint32_t DCKCFGR;		/*!<dedicated clock configuration register */
	__vo uint32_t CKGATENR;		/*!<clocks gated enable register */
	__vo uint32_t DCKCFGR2;		/*!<dedicated clocks configuration register 2 */
}RCC_RegDef_t;

/*
 * peripheral structure for EXTI
 */
typedef struct{
	__vo uint32_t IMR;			/*!<Interrupt mask register */
	__vo uint32_t EMR;			/*!<Event mask register */
	__vo uint32_t RTSR;			/*!<Rising edge selection register */
	__vo uint32_t FTSR;			/*!<Falling edge selection register */
	__vo uint32_t SWIER;		/*!<Software interrupt event register */
	__vo uint32_t PR;			/*!<Pending register */
}EXTI_RegDef_t;

/*
 * peripheral structure for SYSCFG
 */
typedef struct{
	__vo uint32_t MEMRMP;		/*!< memory remap register*/
	__vo uint32_t PMC;			/*!< peripheral mode configuration register*/
	__vo uint32_t EXTICR[4];	/*!< external interrupt configuration register*/
	uint32_t 	  RESERVED1[2];
	__vo uint32_t CMPCR;		/*!< cell control register*/
	uint32_t 	  RESERVED2[2];
	__vo uint32_t CFGR;			/*!< configuration register*/
}SYSCFG_RegDef_t;

/*
 * Peripheral structure for I2C
 */
typedef struct{
	__vo uint32_t CR1;			/*!< I2C control register 1 */
	__vo uint32_t CR2;			/*!< I2C control register 2 */
	__vo uint32_t OAR1;			/*!< I2C own address register 1 */
	__vo uint32_t OAR2;
	__vo uint32_t DR; 			/*!< I2C data register */
	__vo uint32_t SR1;			/*!< I2C status register */
	__vo uint32_t SR2;
	__vo uint32_t CCR;			/*!< I2C clock control register */
	__vo uint32_t TRISE;		/*!< I2C TRISE register */
	__vo uint32_t FLTR;			/*!< I2C FLTR register */
}I2C_RegDef_t;

/*
 * Peripheral definition (Peripheral Base Address typecasted to xxx_RegDef_t)
 */
//GPIOs
#define GPIOA 						((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB 						((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC 						((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD 						((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE 						((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF 						((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG 						((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH 						((GPIO_RegDef_t*)GPIOH_BASEADDR)

//RCC
#define RCC							((RCC_RegDef_t*)RCC_BASEADDR)

//EXTI
#define EXTI						((EXTI_RegDef_t*)EXTI_BASEADDR)

//SYSCFG
#define SYSCFG						((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

//I2C
#define I2C1						((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2						((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3						((I2C_RegDef_t*)I2C3_BASEADDR)

/*
 * Clock Enable for GPIOx
 */
#define GPIOA_PCLK_EN()				(RCC->AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()				(RCC->AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN()				(RCC->AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN()				(RCC->AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN()				(RCC->AHB1ENR |= (1 << 4))
#define GPIOF_PCLK_EN()				(RCC->AHB1ENR |= (1 << 5))
#define GPIOG_PCLK_EN()				(RCC->AHB1ENR |= (1 << 6))
#define GPIOH_PCLK_EN()				(RCC->AHB1ENR |= (1 << 7))

/*
 * Clock enable for I2C
 */
#define I2C1_PCLK_EN()				(RCC->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()				(RCC->APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN()				(RCC->APB1ENR |= (1 << 23))

/*
 * Clock enable for SPI
 */
#define SPI1_PCLK_EN()				(RCC->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN()				(RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()				(RCC->APB1ENR |= (1 << 15))
#define SPI4_PCLK_EN()				(RCC->APB2ENR |= (1 << 13))

/*
 * Clock enable for USART & UART
 */
#define USART1_PCLK_EN()			(RCC->APB2ENR |= (1 << 4))
#define USART2_PLCK_EN()			(RCC->APB1ENR |= (1 << 17))
#define USART3_PLCK_EN()			(RCC->APB1ENR |= (1 << 18))
#define USART6_PCLK_EN()			(RCC->APB2ENR |= (1 << 5))
#define UART4_PLCK_EN()				(RCC->APB1ENR |= (1 << 19))
#define UART5_PLCK_EN()				(RCC->APB1ENR |= (1 << 20))

/*
 * Clock enable for SYSCFG
 */
#define SYSCFG_PCLK_EN()			(RCC->APB2ENR |= (1 << 14))

/*
 * Clock disable for GPIOx
 */
#define GPIOA_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI()				(RCC->AHB1ENR &= ~(1 << 7))

/*
 * Clock disable for I2C
 */
#define I2C1_PCLK_DI()				(RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()				(RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()				(RCC->APB1ENR &= ~(1 << 23))

/*
 * Clock disable for SPI
 */
#define SPI1_PCLK_DI()				(RCC->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI()				(RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI()				(RCC->APB1ENR &= ~(1 << 15))
#define SPI4_PCLK_DI()				(RCC->APB2ENR &= ~(1 << 13))

/*
 * Clock disable for USART & UART
 */
#define USART1_PCLK_DI()			(RCC->APB2ENR &= ~(1 << 4))
#define USART2_PLCK_DI()			(RCC->APB1ENR &= ~(1 << 17))
#define USART3_PLCK_DI()			(RCC->APB1ENR &= ~(1 << 18))
#define USART6_PCLK_DI()			(RCC->APB2ENR &= ~(1 << 5))
#define UART4_PLCK_DI()				(RCC->APB1ENR &= ~(1 << 19))
#define UART5_PLCK_DI()				(RCC->APB1ENR &= ~(1 << 20))

/*
 * Clock disable for SYSCFG
 */
#define SYSCFG_PCLK_DI()			(RCC->APB2ENR &= ~(1 << 14))

/*
 * Macros to reset the GPIOx port
 */
#define GPIOA_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0));}while(0)
#define GPIOB_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1));}while(0)
#define GPIOC_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2));}while(0)
#define GPIOD_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3));}while(0)
#define GPIOE_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4));}while(0)
#define GPIOF_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 5)); (RCC->AHB1RSTR &= ~(1 << 5));}while(0)
#define GPIOG_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 6)); (RCC->AHB1RSTR &= ~(1 << 6));}while(0)
#define GPIOH_REG_RESET()					do{(RCC->AHB1RSTR |= (1 << 7)); (RCC->AHB1RSTR &= ~(1 << 7));}while(0)

/*
 * macros of GPIO port to port code conversion
 */
#define GPIO_BASEADDR_TO_PORTCODE(x)		((x == GPIOA) ? 0 :\
											(x == GPIOB) ? 1 :\
											(x == GPIOC) ? 2 :\
											(x == GPIOD) ? 3 :\
											(x == GPIOE) ? 4 :\
											(x == GPIOF) ? 5 :\
											(x == GPIOG) ? 6 :\
											(x == GPIOH) ? 7 :0)


/*
 * Macros of IRQ(Interrupt Request) Numbers of STM32F446xx MCU
 */
#define IRQ_NUM_EXTI0						6
#define IRQ_NUM_EXTI1						7
#define IRQ_NUM_EXTI2						8
#define IRQ_NUM_EXTI3						9
#define IRQ_NUM_EXTI4						10
#define IRQ_NUM_EXTI9_5						23
#define IRQ_NUM_EXTI15_10					40

/*
 * NVIC Priorities (0 to 15, where 0 is the highest)
 */
#define NVIC_IRQ_PRIO0						0
#define NVIC_IRQ_PRIO1						1
#define NVIC_IRQ_PRIO2						2
#define NVIC_IRQ_PRIO3						3
#define NVIC_IRQ_PRIO4						4
#define NVIC_IRQ_PRIO5						5
#define NVIC_IRQ_PRIO6						6
#define NVIC_IRQ_PRIO7						7
#define NVIC_IRQ_PRIO8						8
#define NVIC_IRQ_PRIO9						9
#define NVIC_IRQ_PRIO10						10
#define NVIC_IRQ_PRIO11						11
#define NVIC_IRQ_PRIO12						12
#define NVIC_IRQ_PRIO13						13
#define NVIC_IRQ_PRIO14						14
#define NVIC_IRQ_PRIO15						15

/******************************** Bit position definitions for I2C peripherals ***************************************/
/*
 * Bit position definition CR1
 */
#define I2C_CR1_PE							0
#define I2C_CR1_SMBUS						1
#define I2C_CR1_SMBTYPE						3
#define I2C_CR1_ENARP						4
#define I2C_CR1_ENPEC						5
#define I2C_CR1_ENGC						6
#define I2C_CR1_NOSTRECH					7
#define I2C_CR1_START						8
#define I2C_CR1_STOP						9
#define I2C_CR1_ACK							10
#define I2C_CR1_POS							11
#define I2C_CR1_PEC							12
#define I2C_CR1_ALERT						13
#define I2C_CR1_SWRST						15

/*
 * Bit position definition CR2
 */
#define I2C_CR2_FREQ						0
#define I2C_CR2_ITERR_EN					8
#define I2C_CR2_ITEVT_EN					9
#define I2C_CR2_ITBUF_EN					10
#define I2C_CR2_DMA_EN						11
#define I2C_CR2_LAST						12

/*
 * Bit position definition SR1
 */
#define I2C_SR1_SB							0
#define I2C_SR1_ADDR						1
#define I2C_SR1_BTF							2
#define I2C_SR1_ADD10						3
#define I2C_SR1_STOPF						4
#define I2C_SR1_RxNE						6
#define I2C_SR1_TxE							7
#define I2C_SR1_BERR						8
#define I2C_SR1_ARLO						9
#define I2C_SR1_AF							10
#define I2C_SR1_OVR							11
#define I2C_SR1_PECERR						12
#define I2C_SR1_TIMEOUT						14
#define I2C_SR1_SMBALERT					15

/*
 * Bit position definition SR2
 */
#define I2C_SR2_MSL							0
#define I2C_SR2_BUSY						1
#define I2C_SR2_TRA							2
#define I2C_SR2_GENCALL						4
#define I2C_SR2_SMBDEFAULT					5
#define I2C_SR2_SMBHOST						6
#define I2C_SR2_DUALF						7
#define I2C_SR2_PEC							8

/*
 * Bit position definition CCR
 */
#define I2C_CCR_CCR							0
#define I2C_CCR_DUTY						14
#define I2C_CCR_F_S							15


//Some generic macros
#define ENABLE 								1
#define DISABLE								0
#define SET									ENABLE
#define RESET								DISABLE
#define GPIO_PIN_SET						SET
#define GPIO_PIN_RESET						RESET



#include "STM32F446xx_GPIO_Driver.h"
#include "STM32F446xx_I2C_Driver.h"


#endif /* INC_STM32F446XX_H_ */
