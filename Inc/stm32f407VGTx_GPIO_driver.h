/*
 * stm32f407VGTx_GPIO_driver.h
 *
 *  Created on: Aug 24, 2026
 *      Author: harri
 */

#ifndef INC_STM32F407VGTX_GPIO_DRIVER_H_
#define INC_STM32F407VGTX_GPIO_DRIVER_H_

#include "stm32f407VGTx.h"

/*GPIO Modes*/
typedef enum
{
    GPIO_MODE_IN = 0,
    GPIO_MODE_OUT,
    GPIO_MODE_ALTFN,
    GPIO_MODE_ANALOG
} GPIO_PinMode_t;

/*GPIO IRQ Trigger Modes*/
typedef enum {
	GPIO_IRQ_RT = 0,
	GPIO_IRQ_FT,
	GPIO_IRQ_RTFT
}GPIO_Trigger_t;

/* GPIO Pin Configuration structure */

typedef struct {
	uint8_t GPIO_PinNum;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinPUPDCtrl;
	uint8_t GPIO_PinOPtype;
	uint8_t GPIO_PinAltFnMode;

}GPIO_PinConfig_t;

/* GPIO Pin Handle structure */

typedef struct {
	GPIO_RegDef_t *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;


/* APIs supported by this driver */

/* Assign port code to GPIO Handle */
void GPIO_PORT_ASSIGN (GPIO_Handle_t* pGPIO_Handle, GPIO_RegDef_t * pGPIOx);

/* Peripheral clock control*/
void GPIO_PCLK_CTRL (GPIO_RegDef_t *pGPIOx, uint8_t EnableState );

/*GPIO Pin Initialization */
void GPIO_Init(GPIO_Handle_t *pGPIO_Handle);

/*GPIO Pin De-Initialization*/
void GPIO_DeInit (GPIO_RegDef_t *pGPIOx);

/*GPIO Read and Write */
uint8_t GPIO_PinRead (GPIO_RegDef_t *pGPIOx, uint8_t PinNum);
uint16_t GPIO_PortRead (GPIO_RegDef_t *pGPIOx);
void GPIO_PinWrite (GPIO_RegDef_t *pGPIOx, uint8_t PinNum, uint8_t WriteData);
void GPIO_PortWrite (GPIO_RegDef_t *pGPIOx, uint16_t WriteData);
void GPIO_PinToggle (GPIO_RegDef_t *pGPIOx, uint8_t PinNum);

void GPIO_IRQInterruptConfig (GPIO_Handle_t *pGPIO_Handle, uint8_t TriggerType);
void GPIO_IRQEnable(uint8_t IRQNum);
void GPIO_IRQDisable(uint8_t IRQNum);
void GPIO_IRQPriorityConfig(uint8_t IRQNum, uint8_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNum);

#endif /* INC_STM32F407VGTX_GPIO_DRIVER_H_ */
