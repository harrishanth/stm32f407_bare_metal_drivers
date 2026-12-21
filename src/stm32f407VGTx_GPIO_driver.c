/*
 * stm32f407VGTx_GPIO_driver.c
 *
 *  Created on: Aug 24, 2026
 *      Author: harri
 */

#include "stm32f407VGTx_GPIO_driver.h"

/* Peripheral clock control*/
void GPIO_PCLK_CTRL (GPIO_RegDef_t *pGPIOx, uint8_t EnableState ){

	if (EnableState == ENABLE){
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_EN();
		}else if (pGPIOx == GPIOB){
			GPIOB_PCLK_EN();
		}else if (pGPIOx == GPIOC){
			GPIOC_PCLK_EN();
		}else if (pGPIOx == GPIOD){
			GPIOD_PCLK_EN();
		}else if (pGPIOx == GPIOE){
			GPIOE_PCLK_EN();
		}else if (pGPIOx == GPIOF){
			GPIOF_PCLK_EN();
		}else if (pGPIOx == GPIOG){
			GPIOG_PCLK_EN();
		}else if (pGPIOx == GPIOH){
			GPIOH_PCLK_EN();
		}else if (pGPIOx == GPIOI){
			GPIOI_PCLK_EN();
		}
	}else if (EnableState == DISABLE){
		if(pGPIOx == GPIOA){
			GPIOA_PCLK_DI();
		}else if (pGPIOx == GPIOB){
			GPIOB_PCLK_DI();
		}else if (pGPIOx == GPIOC){
			GPIOC_PCLK_DI();
		}else if (pGPIOx == GPIOD){
			GPIOD_PCLK_DI();
		}else if (pGPIOx == GPIOE){
			GPIOE_PCLK_DI();
		}else if (pGPIOx == GPIOF){
			GPIOF_PCLK_DI();
		}else if (pGPIOx == GPIOG){
			GPIOG_PCLK_DI();
		}else if (pGPIOx == GPIOH){
			GPIOH_PCLK_DI();
		}else if (pGPIOx == GPIOI){
			GPIOI_PCLK_DI();
		}
	}
}


/*GPIO Pin Initialization */
void GPIO_Init(GPIO_Handle_t *pGPIO_Handle){
	//Enable Peripheral clock
	GPIO_PCLK_CTRL(pGPIO_Handle->pGPIOx, ENABLE);

	//Set Pin Configuration
	//Pin Mode
	pGPIO_Handle->pGPIOx->MODER &=  ~(0x3U << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*2));
	pGPIO_Handle->pGPIOx->MODER |=	(pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*2));
	//Pin Pull up/Pull Down
	pGPIO_Handle->pGPIOx->PUPDR &=  ~(0x3U << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*2));
	pGPIO_Handle->pGPIOx->PUPDR |=	(pGPIO_Handle->GPIO_PinConfig.GPIO_PinPUPDCtrl << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*2));

	if (((pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode)== GPIO_MODE_OUT) || ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode)== GPIO_MODE_ALTFN)) {

		//Pin output Speed
		pGPIO_Handle->pGPIOx->OSPEEDR &=  ~(0x3U << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*2));
		pGPIO_Handle->pGPIOx->OSPEEDR |=  (pGPIO_Handle->GPIO_PinConfig.GPIO_PinSpeed << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*2));
		//Pin Output type
		pGPIO_Handle->pGPIOx->OTYPER &=  ~(0x1U << (pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum));
		pGPIO_Handle->pGPIOx->OTYPER |=  (pGPIO_Handle->GPIO_PinConfig.GPIO_PinOPtype << (pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum));
	}

	//Pin Alternate Function, low and high register
	if ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinMode)== GPIO_MODE_ALTFN){
		if ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)<= 0x7) {
			pGPIO_Handle->pGPIOx->LAFR &=  ~(0xFU << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*4));
			pGPIO_Handle->pGPIOx->LAFR |=  (pGPIO_Handle->GPIO_PinConfig.GPIO_PinAltFnMode << ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)*4));
		} else if ((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)>= 0x8){
			pGPIO_Handle->pGPIOx->HAFR &=  ~(0xFU << (((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)-8)*4));
			pGPIO_Handle->pGPIOx->HAFR |=  (pGPIO_Handle->GPIO_PinConfig.GPIO_PinAltFnMode << (((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)-8)*4));
		}
	}
}

/*GPIO Pin De-Initialization*/
void GPIO_DeInit (GPIO_RegDef_t *pGPIOx){
	if(pGPIOx == GPIOA){
		GPIOA_RST();
	}else if (pGPIOx == GPIOB){
		GPIOB_RST();
	}else if (pGPIOx == GPIOC){
		GPIOC_RST();
	}else if (pGPIOx == GPIOD){
		GPIOD_RST();
	}else if (pGPIOx == GPIOE){
		GPIOE_RST();
	}else if (pGPIOx == GPIOF){
		GPIOF_RST();
	}else if (pGPIOx == GPIOG){
		GPIOG_RST();
	}else if (pGPIOx == GPIOH){
		GPIOH_RST();
	}else if (pGPIOx == GPIOI){
		GPIOI_RST();
	}
}

/*GPIO Read and Write */
uint8_t GPIO_PinRead (GPIO_RegDef_t *pGPIOx, uint8_t PinNum){
	return (uint8_t)((pGPIOx->IDR >> PinNum) & (0x1U));
}
uint16_t GPIO_PortRead (GPIO_RegDef_t *pGPIOx){
	return (uint16_t)(pGPIOx->IDR);
}
void GPIO_PinWrite (GPIO_RegDef_t *pGPIOx, uint8_t PinNum, uint8_t WriteData){
	if (WriteData)
		pGPIOx->ODR |= (0x1U << PinNum);
	else
		pGPIOx->ODR &= ~(0x1U << PinNum);
}
void GPIO_PortWrite (GPIO_RegDef_t *pGPIOx, uint16_t WriteData){
	pGPIOx->ODR = WriteData;
}
void GPIO_PinToggle (GPIO_RegDef_t *pGPIOx, uint8_t PinNum){
	pGPIOx->ODR ^= (0x1U << PinNum);
}

//Set SYSCFG and Interrupt Mask
void GPIO_IRQInterruptConfig (GPIO_Handle_t *pGPIO_Handle, uint8_t TriggerType){

	SYSCFG_PCLK_EN();
	uint8_t EXTICRIndex = (pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)/4;
	uint8_t EXTICROffset = (((pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum)%4)*4);
	uint8_t GPIOPortCode = (((uint32_t)(pGPIO_Handle->pGPIOx) - GPIOA_BASEADDR)/ 0x400U);
	SYSCFG->EXTICR[EXTICRIndex] &= ~(0xFU << EXTICROffset);
	SYSCFG->EXTICR[EXTICRIndex] |= (GPIOPortCode << EXTICROffset);

	if (TriggerType == GPIO_IRQ_RT){
		EXTI-> RTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);
		EXTI-> FTSR &= ~(0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);
	}else if (TriggerType == GPIO_IRQ_FT){
		EXTI-> RTSR &= ~(0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);
		EXTI-> FTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);
	}else if (TriggerType == GPIO_IRQ_RTFT){
		EXTI-> RTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);
		EXTI-> FTSR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);
	}

	EXTI->IMR |= (0x1U << pGPIO_Handle->GPIO_PinConfig.GPIO_PinNum);

}

/* Enable and Disable NVIC Interrupt*/
void GPIO_IRQEnable(uint8_t IRQNum){
	uint8_t ISERIndex = IRQNum/32;
	uint8_t ISEROffset = IRQNum % 32;

	NVIC_ISER[ISERIndex] = (0x1U << ISEROffset);
}
void GPIO_IRQDisable(uint8_t IRQNum){
	uint8_t ICERIndex = IRQNum/32;
	uint8_t ICEROffset = IRQNum % 32;

	NVIC_ICER[ICERIndex] = (0x1U << ICEROffset);
}
/*Set NVIC Priority*/
void GPIO_IRQPriorityConfig(uint8_t IRQNum, uint8_t IRQPriority){
	uint8_t IPRIndex = IRQNum/4;
	uint8_t IPROffset = (((IRQNum % 4)*8) + 4);
	NVIC_IPR[IPRIndex] &= ~(0xFU << IPROffset);
	NVIC_IPR[IPRIndex] |= ((IRQPriority & 0xFU) << IPROffset);

}
/*Clear EXTI Pending Bit*/
void GPIO_IRQHandling(uint8_t PinNum){
	if (EXTI->PR & (0x1U << PinNum)){
		EXTI->PR = (0x1U << PinNum);
	}
}
