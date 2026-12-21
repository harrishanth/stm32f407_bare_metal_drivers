/*
 * stm32f407VGTx.h
 *
 *  Created on: Aug 19, 2026
 *      Author: harri
 */

#ifndef INC_STM32F407VGTX_H_
#define INC_STM32F407VGTX_H_

#include <stdint.h>
#include <stddef.h>

/* Define addresses of flash and SRAM memories */

#define FLASH_BASEADDR		0x08000000U
#define SRAM1_BASEADDR		0x20000000U
#define SRAM2_BASEADDR		0x2001C000U
#define SRAM				SRAM1_BASEADDR
#define ROM_BASEADDR		0x1FFF0000U

/* Define addresses of AHBx and ABPx */

#define PERIPH_BASEADDR			0x40000000U
#define APB1PERIPH_BASEADDR		PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR		0x40010000U
#define AHB1PERIPH_BASEADDR		0x40020000U
#define AHB2PERIPH_BASEADDR		0x50000000U

/* Define addresses of peripherals on APB1 */

#define SPI2_BASEADDR			(APB1PERIPH_BASEADDR + 0x3800U)
#define SPI3_BASEADDR			(APB1PERIPH_BASEADDR + 0x3C00U)
#define USART2_BASEADDR			(APB1PERIPH_BASEADDR + 0x4400U)
#define USART3_BASEADDR			(APB1PERIPH_BASEADDR + 0x4800U)
#define UART4_BASEADDR			(APB1PERIPH_BASEADDR + 0x4C00U)
#define UART5_BASEADDR			(APB1PERIPH_BASEADDR + 0x5000U)
#define I2C1_BASEADDR			(APB1PERIPH_BASEADDR + 0x5400U)
#define I2C2_BASEADDR			(APB1PERIPH_BASEADDR + 0x5800U)
#define I2C3_BASEADDR			(APB1PERIPH_BASEADDR + 0x5C00U)
#define CAN1_BASEADDR			(APB1PERIPH_BASEADDR + 0x6400U)
#define CAN2_BASEADDR			(APB1PERIPH_BASEADDR + 0x6800U)

/* Define addresses of peripherals on APB2 */

#define USART1_BASEADDR			(APB2PERIPH_BASEADDR + 0x1000U)
#define USART6_BASEADDR			(APB2PERIPH_BASEADDR + 0x1400U)
#define SPI1_BASEADDR			(APB2PERIPH_BASEADDR + 0x3000U)
#define SYSCFG_BASEADDR			(APB2PERIPH_BASEADDR + 0x3800U)
#define EXTI_BASEADDR			(APB2PERIPH_BASEADDR + 0x3C00U)

/* Define addresses of peripherals on AHB1 */

#define GPIOA_BASEADDR 			(AHB1PERIPH_BASEADDR)
#define GPIOB_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x0400U)
#define GPIOC_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x0800U)
#define GPIOD_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x0C00U)
#define GPIOE_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x1000U)
#define GPIOF_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x1400U)
#define GPIOG_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x1800U)
#define GPIOH_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x1C00U)
#define GPIOI_BASEADDR 			(AHB1PERIPH_BASEADDR + 0x2000U)
#define RCC_BASEADDR			(AHB1PERIPH_BASEADDR + 0x3800U)

/*NVIC BaseAddresses*/
#define NVIC_ISER_BASEADDR		0xE000E100U
#define NVIC_ICER_BASEADDR		0XE000E180U
#define NVIC_IPR_BASEADDR		0xE000E400U
#define NVIC_ICPR_BASEADDR		0xE000E280U

typedef enum {
	DISABLE =0,
	ENABLE
}EnableStates_t;

/* Peripheral register structures */


/* GPIO register structure  */

typedef struct {
	volatile uint32_t MODER; 	  //mode register 									- offset: 0x00
	volatile uint32_t OTYPER;     //output type register 							- offset: 0x04
	volatile uint32_t OSPEEDR;    //output speed register 							- offset: 0x08
	volatile uint32_t PUPDR; 	  //pull up/pull down register 						- offset: 0x0C
	volatile uint32_t IDR; 		  //input data register 							- offset: 0x10
	volatile uint32_t ODR; 		  //output data register 							- offset: 0x14
	volatile uint32_t BSRR;		  //bit set/reset register 							- offset: 0x18
	volatile uint32_t LCKR;		  //configuration lock register 					- offset: 0x1C
	volatile uint32_t LAFR; 	  //alternate function low register					- offset: 0x20
	volatile uint32_t HAFR;		  //alternate function high register 			    - offset: 0x24
}GPIO_RegDef_t;

/* RCC register structure */

typedef struct {
	volatile uint32_t CR; 		  //clock control register							- offset: 0x00
	volatile uint32_t PLLCFGR; 	  //PLL configuration register						- offset: 0x04
	volatile uint32_t CFGR; 	  //clock configuration register					- offset: 0x08
	volatile uint32_t CIR; 		  //clock interrupt register 						- offset: 0x0C
	volatile uint32_t AHB1RSTR;   //AHB1 reset register								- offset: 0x10
	volatile uint32_t AHB2RSTR;   //AHB2 reset register								- offset: 0x14
	volatile uint32_t AHB3RSTR;   //AHB3 reset register								- offset: 0x18
	uint32_t 		  RESERVED0;
	volatile uint32_t APB1RSTR;   //ABP1 reset register 							- offset: 0x20
	volatile uint32_t APB2RSTR;   //ABP2 reset register					            - offset: 0x24
	uint32_t 		  RESERVED1[2];
	volatile uint32_t AHB1ENR; 	  //AHB1 clock enable register 					    - offset: 0x30
	volatile uint32_t AHB2ENR; 	  //AHB2 clock enable register 				    	- offset: 0x34
	volatile uint32_t AHB3ENR; 	  //AHB3 clock enable register				        - offset: 0x38
	uint32_t   		  RESERVED2;
	volatile uint32_t APB1ENR; 	  //ABP1 clock enable register					    - offset: 0x40
	volatile uint32_t APB2ENR; 	  //ABP2 clock enable register					    - offset: 0x44
	uint32_t 		  RESERVED3[2];
	volatile uint32_t AHB1LPENR;  //AHB1 clock enable in low power mode register    - offset: 0x50
	volatile uint32_t AHB2LPENR;  //AHB2 clock enable in low power mode register    - offset: 0x54
	volatile uint32_t AHB3LPENR;  //AHB3 clock enable in low power mode register    - offset: 0x58
	uint32_t 		  RESERVED4;
	volatile uint32_t APB1LPENR;  //APB1 clock enable in low power mode register    - offset: 0x60
	volatile uint32_t APB2LPENR;  //APB2 clock enable in low power mode register    - offset: 0x64
	uint32_t 		  RESERVED5[2];
	volatile uint32_t BDCR; 	  //Backup domain control register					- offset: 0x70
	volatile uint32_t CSR; 		  //clock control & status register					- offset: 0x74
	uint32_t 		  RESERVED6[2];
	volatile uint32_t SSCGR;	  //spread spectrum clock generation register		- offset: 0x80
	volatile uint32_t PLLI2SCFGR; //PPLI2S configuration register				    - offset: 0x84
}RCC_RegDef_t;

/*SPI peripheral register structure*/
typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t CRCPR;
	volatile uint32_t RXCRCR;
	volatile uint32_t TXCRCR;
	volatile uint32_t I2SCFGR;
	volatile uint32_t ISSPR;
}SPI_RegDef_t;

/*SYSCFG register Structure*/
typedef struct{
	volatile uint32_t MEMRMP;
	volatile uint32_t PMC;
	volatile uint32_t EXTICR[4];
	uint32_t RESERVED[2];
	volatile uint32_t CMPCR;
}SYSCFG_RegDef_t;

/*EXTI register Structure*/
typedef struct {
	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;
}EXTI_RegDef_t;

/*I2C register Structure*/
typedef struct {
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRISE;
	volatile uint32_t FLTR;
}I2C_RegDef_t;

typedef struct{
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t BRR;
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t GTPR;
}USART_RegDef_t;

/* Definitions of pointers for peripheral and NVIC register base addresses */

#define GPIOA 					((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB 					((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC 					((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD 					((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE 					((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF 					((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG 					((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH 					((GPIO_RegDef_t*)GPIOH_BASEADDR)
#define GPIOI 					((GPIO_RegDef_t*)GPIOI_BASEADDR)

#define SPI1					((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2					((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3					((SPI_RegDef_t*)SPI3_BASEADDR)

#define RCC						((RCC_RegDef_t*)RCC_BASEADDR)
#define SYSCFG					((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)
#define EXTI					((EXTI_RegDef_t*)EXTI_BASEADDR)

#define I2C1					((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2					((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3					((I2C_RegDef_t*)I2C3_BASEADDR)

#define USART1					((USART_RegDef_t*)USART1_BASEADDR)
#define USART2					((USART_RegDef_t*)USART2_BASEADDR)
#define USART3					((USART_RegDef_t*)USART3_BASEADDR)
#define USART6					((USART_RegDef_t*)USART6_BASEADDR)


#define NVIC_ISER				((volatile uint32_t*)NVIC_ISER_BASEADDR)
#define NVIC_ICER				((volatile uint32_t*)NVIC_ICER_BASEADDR)
#define NVIC_IPR				((volatile uint32_t*)NVIC_IPR_BASEADDR)
#define NVIC_ICPR				((volatile uint32_t*)NVIC_ICPR_BASEADDR)

/*Definitions of peripheral clock enable*/

#define GPIOA_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 0))
#define GPIOB_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 1))
#define GPIOC_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 2))
#define GPIOD_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 3))
#define GPIOE_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 4))
#define GPIOF_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 5))
#define GPIOG_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 6))
#define GPIOH_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 7))
#define GPIOI_PCLK_EN()			(RCC -> AHB1ENR |= (0x1U << 8))

#define SPI1_PCLK_EN()			(RCC -> APB2ENR |= (0x1U << 12))
#define SPI2_PCLK_EN()			(RCC -> APB1ENR |= (0x1U << 14))
#define SPI3_PCLK_EN()			(RCC -> APB1ENR |= (0x1U << 15))

#define I2C1_PCLK_EN()			(RCC -> APB1ENR |= (0x1U << 21))
#define I2C2_PCLK_EN()			(RCC -> APB1ENR |= (0x1U << 22))
#define I2C3_PCLK_EN()			(RCC -> APB1ENR |= (0x1U << 23))

#define USART1_PCLK_EN()		(RCC -> APB2ENR |= (0x1U << 4))
#define USART2_PCLK_EN()		(RCC -> APB1ENR |= (0x1U << 17))
#define USART3_PCLK_EN()		(RCC -> APB1ENR |= (0x1U << 18))
#define USART6_PCLK_EN()		(RCC -> APB2ENR |= (0x1U << 5))


/*Definition of SYSCFG clock enable*/
#define SYSCFG_PCLK_EN()		(RCC -> APB2ENR |= (0x1U << 14))


/*Definitions of peripheral clock disable*/

#define GPIOA_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 0))
#define GPIOB_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 1))
#define GPIOC_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 2))
#define GPIOD_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 3))
#define GPIOE_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 4))
#define GPIOF_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 5))
#define GPIOG_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 6))
#define GPIOH_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 7))
#define GPIOI_PCLK_DI()			(RCC -> AHB1ENR &= ~(0x1U << 8))

#define SPI1_PCLK_DI()			(RCC -> APB2ENR &= ~(0x1U << 12))
#define SPI2_PCLK_DI()			(RCC -> APB1ENR &= ~(0x1U << 14))
#define SPI3_PCLK_DI()			(RCC -> APB1ENR &= ~(0x1U << 15))

#define I2C1_PCLK_DI()			(RCC -> APB1ENR &= ~(0x1U << 21))
#define I2C2_PCLK_DI()			(RCC -> APB1ENR &= ~(0x1U << 22))
#define I2C3_PCLK_DI()			(RCC -> APB1ENR &= ~(0x1U << 23))

#define USART1_PCLK_DI()		(RCC -> APB2ENR &= ~(0x1U << 4))
#define USART2_PCLK_DI()		(RCC -> APB1ENR &= ~(0x1U << 17))
#define USART3_PCLK_DI()		(RCC -> APB1ENR &= ~(0x1U << 18))
#define USART6_PCLK_DI()		(RCC -> APB2ENR &= ~(0x1U << 5))
/*Definitions of RCC reset registers*/

#define GPIOA_RST()			(RCC -> AHB1RSTR |= (0x1U << 0)); (RCC -> AHB1RSTR &= ~(0x1U << 0))
#define GPIOB_RST()			(RCC -> AHB1RSTR |= (0x1U << 1)); (RCC -> AHB1RSTR &= ~(0x1U << 1))
#define GPIOC_RST()			(RCC -> AHB1RSTR |= (0x1U << 2)); (RCC -> AHB1RSTR &= ~(0x1U << 2))
#define GPIOD_RST()			(RCC -> AHB1RSTR |= (0x1U << 3)); (RCC -> AHB1RSTR &= ~(0x1U << 3))
#define GPIOE_RST()			(RCC -> AHB1RSTR |= (0x1U << 4)); (RCC -> AHB1RSTR &= ~(0x1U << 4))
#define GPIOF_RST()			(RCC -> AHB1RSTR |= (0x1U << 5)); (RCC -> AHB1RSTR &= ~(0x1U << 5))
#define GPIOG_RST()			(RCC -> AHB1RSTR |= (0x1U << 6)); (RCC -> AHB1RSTR &= ~(0x1U << 6))
#define GPIOH_RST()			(RCC -> AHB1RSTR |= (0x1U << 7)); (RCC -> AHB1RSTR &= ~(0x1U << 7))
#define GPIOI_RST()			(RCC -> AHB1RSTR |= (0x1U << 8)); (RCC -> AHB1RSTR &= ~(0x1U << 8))

#define SPI1_RST()			(RCC -> APB2RSTR |= (0x1U << 12)); (RCC -> APB2RSTR &= ~(0x1U << 12))
#define SPI2_RST()			(RCC -> APB1RSTR |= (0x1U << 14)); (RCC -> APB1RSTR &= ~(0x1U << 14))
#define SPI3_RST()			(RCC -> APB1RSTR |= (0x1U << 15)); (RCC -> APB1RSTR &= ~(0x1U << 15))

#define I2C1_RST()			(RCC -> APB1RSTR |= (0x1U << 21)); (RCC -> APB1RSTR &= ~(0x1U << 21))
#define I2C2_RST()			(RCC -> APB1RSTR |= (0x1U << 22)); (RCC -> APB1RSTR &= ~(0x1U << 22))
#define I2C3_RST()			(RCC -> APB1RSTR |= (0x1U << 23)); (RCC -> APB1RSTR &= ~(0x1U << 23))

#define USART1_RST()		(RCC -> APB2RST |= (0x1U << 4)); (RCC -> APB2RST &= ~(0x1U << 4))
#define USART2_RST()		(RCC -> APB1RST |= (0x1U << 17)); (RCC -> APB1RST &= ~(0x1U << 17))
#define USART3_RST()		(RCC -> APB1RST |= (0x1U << 18)); (RCC -> APB1RST &= ~(0x1U << 17))
#define USART6_RST()		(RCC -> APB2RST |= (0x1U << 5)); (RCC -> APB2RST &= ~(0x1U << 5))










#endif /* INC_STM32F407VGTX_H_ */
