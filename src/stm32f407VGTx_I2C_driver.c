
#include "stm32f407VGTx_I2C_driver.h"

static void I2C_AddressPhase (I2C_Handle_t *pI2C_Handle, uint8_t DevAddr, uint8_t RW);
static void I2C_GenerateStartCondition (I2C_Handle_t *pI2C_Handle);
static void I2C_GenerateStopCondition (I2C_Handle_t *pI2C_Handle);
static void I2C_ClearAddrFlag (I2C_Handle_t *pI2C_Handle);

static void I2C_EV_SB_Handling(I2C_Handle_t *pI2C_Handle);
static void I2C_EV_ADDR_Handling(I2C_Handle_t *pI2C_Handle);
static void I2C_EV_TXE_Handling(I2C_Handle_t *pI2C_Handle);
static void I2C_EV_RXNE_Handling(I2C_Handle_t *pI2C_Handle);
static void I2C_EV_BTF_Handling(I2C_Handle_t *pI2C_Handle);


void I2C_PCLK_CTRL(I2C_Handle_t *pI2C_Handle, uint8_t EnableState){
	if(EnableState == ENABLE){
		if(pI2C_Handle->pI2Cx == I2C1){
			I2C1_PCLK_EN();
		}else if (pI2C_Handle->pI2Cx == I2C2){
			I2C2_PCLK_EN();
		}else if (pI2C_Handle->pI2Cx == I2C3){
			I2C3_PCLK_EN();
		}
	}else if (EnableState == DISABLE){
		if(pI2C_Handle->pI2Cx == I2C1){
			I2C1_PCLK_DI();
		}else if (pI2C_Handle->pI2Cx == I2C2){
			I2C2_PCLK_DI();
		}else if (pI2C_Handle->pI2Cx == I2C3){
			I2C3_PCLK_DI();
		}
	}
}

void I2C_PCTRL(I2C_Handle_t *pI2C_Handle, uint8_t EnableState){
	if (EnableState == ENABLE){
		pI2C_Handle->pI2Cx->CR1 |= I2C_CR1_PE;
	}else if (EnableState == DISABLE){
		pI2C_Handle->pI2Cx->CR1 &= ~I2C_CR1_PE;
	}
}

void I2C_ACKCtrl(I2C_Handle_t *pI2C_Handle, uint8_t EnableState){
	if (EnableState == ENABLE){
		pI2C_Handle->pI2Cx->CR1 |= I2C_CR1_ACK;
	}else if (EnableState == DISABLE){
		pI2C_Handle->pI2Cx->CR1 &= ~I2C_CR1_ACK;
	}
}

void I2C_POSCtrl(I2C_Handle_t *pI2C_Handle, uint8_t EnableState){
	if (EnableState == ENABLE){
		pI2C_Handle->pI2Cx->CR1 |= I2C_CR1_POS;
	}else if (EnableState == DISABLE){
		pI2C_Handle->pI2Cx->CR1 &= ~I2C_CR1_POS;
	}
}

void I2C_GenerateStartCondition(I2C_Handle_t *pI2C_Handle){
	pI2C_Handle->pI2Cx->CR1 |= I2C_CR1_START;
}

void I2C_GenerateStopCondition(I2C_Handle_t *pI2C_Handle){
	pI2C_Handle->pI2Cx->CR1 |= I2C_CR1_STOP;
}

uint8_t I2C_GetFlagStatus (I2C_Handle_t *pI2C_Handle, uint32_t FlagMask){

	return (FlagMask == (pI2C_Handle->pI2Cx->SR1 & FlagMask));
}

void I2C_ClearAddrFlag(I2C_Handle_t *pI2C_Handle){
	uint32_t dummy_read = 0;
	dummy_read = pI2C_Handle->pI2Cx->SR1;
	dummy_read = pI2C_Handle->pI2Cx->SR2;
	(void)dummy_read;
}

void I2C_AddressPhase (I2C_Handle_t *pI2C_Handle, uint8_t DevAddr, uint8_t RW){
	uint32_t tempreg  = 0;
	tempreg = (((DevAddr & 0x7FU) << 0x1U) | (RW & 0x1U));
	pI2C_Handle->pI2Cx->DR = tempreg;
}

void I2C_AddressPhaseIT (I2C_Handle_t *pI2C_Handle, uint8_t RW){
	uint32_t tempreg  = 0;
	tempreg = (((pI2C_Handle->DevAddr & 0x7FU) << 0x1U) | (RW & 0x1U));
	pI2C_Handle->pI2Cx->DR = tempreg;
}


void I2C_Init (I2C_Handle_t *pI2C_Handle){

	uint32_t tempreg = 0;

	I2C_PCLK_CTRL(pI2C_Handle, ENABLE);

	tempreg |= I2C_SR1_ADDR;
	pI2C_Handle->pI2Cx->CR1 = tempreg;

	tempreg = 0;
	tempreg |= 0x10U; //HSI with AHB and APB prescaler of 1
	pI2C_Handle->pI2Cx->CR2 = tempreg;

	tempreg = 0;
	tempreg |= (pI2C_Handle->I2C_Config.I2C_OwnAddr << 1);
	tempreg |= (0x1U << 14);
	pI2C_Handle->pI2Cx->OAR1 = tempreg;

	tempreg = 0;

	if (pI2C_Handle->I2C_Config.I2C_CLKSpeed <= 100000){
		tempreg |= ((uint32_t)(16000000/(2 * pI2C_Handle->I2C_Config.I2C_CLKSpeed)) & 0xFFFU);

	}else {
		tempreg |= (0x1U << 15);
		if (pI2C_Handle->I2C_Config.I2C_FMDutyCycle == 0x0U){
			tempreg |= ((uint32_t)(16000000U/(3U * pI2C_Handle->I2C_Config.I2C_CLKSpeed)) & 0xFFFU);
		}else if (pI2C_Handle->I2C_Config.I2C_FMDutyCycle == 0x1U){
			tempreg |= ((uint32_t)(16000000U/(25U * pI2C_Handle->I2C_Config.I2C_CLKSpeed)) & 0xFFFU);
		}
	}
	pI2C_Handle->pI2Cx->CCR = tempreg;

	tempreg = 0;

	if (pI2C_Handle->I2C_Config.I2C_FMDutyCycle == 0x0U){
		tempreg |= (((uint32_t)((16000000U * 1000U)/1000000000U) + 1U) & 0x3FU);
	}else if (pI2C_Handle->I2C_Config.I2C_FMDutyCycle == 0x1U){
		tempreg |= (((uint32_t)((16000000U * 300U)/1000000000U) + 1U) & 0x3FU);
	}
	pI2C_Handle->pI2Cx->TRISE = tempreg;
}

void I2C_DeInit(I2C_Handle_t *pI2C_Handle){
	if(pI2C_Handle->pI2Cx == I2C1){
		I2C1_RST();
	}else if (pI2C_Handle->pI2Cx == I2C2){
		I2C2_RST();
	}else if (pI2C_Handle->pI2Cx == I2C3){
		I2C3_RST();
	}
}

void I2C_MasterTransmit(I2C_Handle_t *pI2C_Handle, uint8_t *pTXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr){

	I2C_GenerateStartCondition(pI2C_Handle);

	while(! I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_SB));

	I2C_AddressPhase (pI2C_Handle, DevAddr, I2C_WRITE );

	while(! I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_ADDR));

	I2C_ClearAddrFlag (pI2C_Handle);

	while(Len > 0){
		while (! I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_TXE));
		pI2C_Handle->pI2Cx->DR = *pTXBuffer;
		pTXBuffer += 1;
		Len -= 1;
	}

	while (! I2C_GetFlagStatus (pI2C_Handle, (I2C_SR1_TXE | I2C_SR1_BTF	) ) );

	if (Sr == DISABLE){
		I2C_GenerateStopCondition(pI2C_Handle);
	}
}

void I2C_MasterReceive (I2C_Handle_t *pI2C_Handle, uint8_t *pRXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr){

	I2C_GenerateStartCondition (pI2C_Handle);

	while(! I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_SB));

	I2C_AddressPhase(pI2C_Handle, DevAddr, I2C_READ);

	while (! I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_ADDR));


	if (Len == 1){

		I2C_ACKCtrl(pI2C_Handle, DISABLE);
		I2C_ClearAddrFlag(pI2C_Handle);
		while(!I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_RXNE));
		if (Sr == DISABLE){
			I2C_GenerateStopCondition(pI2C_Handle);
		}
		*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);

	}

	if (Len == 2){

		I2C_ACKCtrl(pI2C_Handle, DISABLE);
		I2C_POSCtrl(pI2C_Handle, ENABLE);
		I2C_ClearAddrFlag(pI2C_Handle);

		while(!I2C_GetFlagStatus(pI2C_Handle, (I2C_SR1_RXNE | I2C_SR1_BTF ) ) );

		if (Sr == DISABLE){
			I2C_GenerateStopCondition(pI2C_Handle);
		}

		*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);
		pRXBuffer += 1;
		while(!I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_RXNE));
		*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);

		I2C_POSCtrl(pI2C_Handle, DISABLE);
	}

	if (Len > 2){
		I2C_ClearAddrFlag(pI2C_Handle);

		while (Len > 3){
			while(!I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_RXNE));
			*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);
			pRXBuffer += 1;
			Len -=1;
		}

		while(!I2C_GetFlagStatus(pI2C_Handle, (I2C_SR1_RXNE | I2C_SR1_BTF) ) );
		I2C_ACKCtrl(pI2C_Handle, DISABLE);
		*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);
		pRXBuffer += 1;

		while(!I2C_GetFlagStatus(pI2C_Handle, (I2C_SR1_RXNE | I2C_SR1_BTF) ) );
		if (Sr == DISABLE){
			I2C_GenerateStopCondition(pI2C_Handle);
		}

		*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);
		pRXBuffer += 1;
		while(!I2C_GetFlagStatus(pI2C_Handle, I2C_SR1_RXNE));
		*pRXBuffer = (uint8_t)(pI2C_Handle->pI2Cx->DR);
	}

	I2C_ACKCtrl(pI2C_Handle, ENABLE);
}

void I2C_MasterTransmitIT(I2C_Handle_t *pI2C_Handle, uint8_t *pTXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr){

	if (pI2C_Handle->TXRXState != I2C_READY ){
		return;
	}

	pI2C_Handle->pTXBuffer = pTXBuffer;
	pI2C_Handle->TXLen = Len;
	pI2C_Handle->DevAddr = DevAddr;
	pI2C_Handle->Sr = Sr;
	pI2C_Handle->TXRXState = I2C_BUSY_TX;

	pI2C_Handle->pI2Cx->CR2 |= I2C_CR2_ITERREN;
	pI2C_Handle->pI2Cx->CR2 |= I2C_CR2_ITEVTEN;
	pI2C_Handle->pI2Cx->CR2 |= I2C_CR2_ITBUFEN;

	I2C_GenerateStartCondition(pI2C_Handle);

}

void I2C_MasterReceiveIT(I2C_Handle_t *pI2C_Handle, uint8_t *pRXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr){
	if (pI2C_Handle->TXRXState != I2C_READY){
		return;
	}

	pI2C_Handle->pRXBuffer = pRXBuffer;
	pI2C_Handle->RXLen = Len;
	pI2C_Handle->RXLenInitial = Len;
	pI2C_Handle->DevAddr = DevAddr;
	pI2C_Handle->Sr = Sr;
	pI2C_Handle->TXRXState = I2C_BUSY_RX;

	pI2C_Handle->pI2Cx->CR2 |= I2C_CR2_ITERREN;
	pI2C_Handle->pI2Cx->CR2 |= I2C_CR2_ITEVTEN;
	pI2C_Handle->pI2Cx->CR2 |= I2C_CR2_ITBUFEN;

	I2C_GenerateStartCondition(pI2C_Handle);

}

void I2C_IRQEnable (uint8_t IRQNum){
	uint8_t ISERIndex = IRQNum / 32;
	uint8_t ISEROffset = IRQNum % 32;
	NVIC_ISER[ISERIndex] = (0x1U << ISEROffset);
}

void I2C_IRQDisable (uint8_t IRQNum){
	uint8_t ICERIndex = IRQNum / 32;
	uint8_t ICEROffset = IRQNum % 32;
	NVIC_ICER[ICERIndex] = (0x1U << ICEROffset);
}

void I2C_IRQPriorityConfig (uint8_t IRQNum, uint8_t IRQPriority){
	uint8_t IRPIndex = IRQNum/4;
	uint8_t IRPOffset = (((IRQNum % 4) * 8) + 4);

	NVIC_IPR[IRPIndex] &= ~(0xFU << IRPOffset);
	NVIC_IPR[IRPIndex] |= ((IRQPriority & 0xFU) << IRPOffset);
}

static void I2C_EV_SB_Handling(I2C_Handle_t *pI2C_Handle){
	if (pI2C_Handle->TXRXState == I2C_BUSY_TX){
		I2C_AddressPhaseIT(pI2C_Handle, I2C_WRITE);
	}else if (pI2C_Handle->TXRXState == I2C_BUSY_RX){
		I2C_AddressPhaseIT(pI2C_Handle, I2C_READ);
	}
}

static void I2C_EV_ADDR_Handling(I2C_Handle_t *pI2C_Handle){
	if(pI2C_Handle->TXRXState == I2C_BUSY_TX){
		I2C_ClearAddrFlag(pI2C_Handle);

	}else if (pI2C_Handle->TXRXState == I2C_BUSY_RX){

		if(pI2C_Handle->RXLen == 1){
			I2C_ACKCtrl(pI2C_Handle, DISABLE);
			I2C_ClearAddrFlag(pI2C_Handle);

		}else if (pI2C_Handle->RXLen == 2){
			I2C_ACKCtrl(pI2C_Handle, DISABLE);
			I2C_POSCtrl(pI2C_Handle, ENABLE);
			I2C_ClearAddrFlag(pI2C_Handle);

		}else if (pI2C_Handle->RXLen > 2){
			I2C_ClearAddrFlag(pI2C_Handle);
		}
	}
}

static void I2C_EV_TXE_Handling(I2C_Handle_t *pI2C_Handle){

	if (pI2C_Handle->TXLen > 0){
	pI2C_Handle->pI2Cx->DR = *(pI2C_Handle->pTXBuffer);
	pI2C_Handle->pTXBuffer += 1;
	pI2C_Handle->TXLen -= 1;
	}
}

static void I2C_EV_RXNE_Handling(I2C_Handle_t *pI2C_Handle){
	if (pI2C_Handle->RXLen == 1){
		if (pI2C_Handle->RXLenInitial == 1){
			if (pI2C_Handle->Sr == DISABLE){
				I2C_GenerateStopCondition(pI2C_Handle);
			}
		}
		*(pI2C_Handle->pRXBuffer) = (uint8_t)(pI2C_Handle->pI2Cx->DR);
		I2C_CloseReceive(pI2C_Handle);
		I2C_Callback(pI2C_Handle, I2C_EVENT_RX_COMPLETE);

	}else if(pI2C_Handle->RXLen > 3){
		*(pI2C_Handle->pRXBuffer) = (uint8_t)(pI2C_Handle->pI2Cx->DR);
		pI2C_Handle->pRXBuffer += 1;
		pI2C_Handle->RXLen -= 1;
	}
}

static void I2C_EV_BTF_Handling(I2C_Handle_t *pI2C_Handle){
	if(pI2C_Handle->TXRXState == I2C_BUSY_TX){
		if((pI2C_Handle->pI2Cx->SR1 & I2C_SR1_TXE) != 0x0U){
			if(pI2C_Handle->TXLen == 0){
				if (pI2C_Handle->Sr == DISABLE){
					I2C_GenerateStopCondition(pI2C_Handle);
				}
				I2C_CloseTransmit(pI2C_Handle);
				I2C_Callback(pI2C_Handle, I2C_EVENT_TX_COMPLETE);
			}
		}
	}else if (pI2C_Handle->TXRXState == I2C_BUSY_RX){
		if((pI2C_Handle->pI2Cx->SR1 & I2C_SR1_RXNE) != 0x0U){
			if (pI2C_Handle->RXLenInitial == 2){
				if(pI2C_Handle->RXLen == 2){
					if (pI2C_Handle->Sr == DISABLE){
						I2C_GenerateStopCondition(pI2C_Handle);
					}
					*(pI2C_Handle->pRXBuffer) = (uint8_t)(pI2C_Handle->pI2Cx->DR);
					pI2C_Handle->pRXBuffer += 1;
					pI2C_Handle->RXLen -=1;
				}
			}else if (pI2C_Handle->RXLenInitial > 2){
				if (pI2C_Handle->RXLen == 3){
					I2C_ACKCtrl(pI2C_Handle,DISABLE);
					*(pI2C_Handle->pRXBuffer) = (uint8_t)(pI2C_Handle->pI2Cx->DR);
					pI2C_Handle->pRXBuffer += 1;
					pI2C_Handle->RXLen -=1;
				} else if (pI2C_Handle->RXLen == 2){
					if (pI2C_Handle->Sr == DISABLE){
						I2C_GenerateStopCondition(pI2C_Handle);
					}
					*(pI2C_Handle->pRXBuffer) = (uint8_t)(pI2C_Handle->pI2Cx->DR);
					pI2C_Handle->pRXBuffer += 1;
					pI2C_Handle->RXLen -=1;
				}
			}
		}
	}
}

void I2C_EV_IRQHandling(I2C_Handle_t *pI2C_Handle){

	uint32_t I2C_SR1_cache = pI2C_Handle->pI2Cx->SR1;

	uint32_t I2C_CR2_cache = pI2C_Handle->pI2Cx->CR2;

	if (((I2C_SR1_cache & I2C_SR1_SB) != 0x0U ) && ((I2C_CR2_cache & I2C_CR2_ITEVTEN) != 0x0U)){
		I2C_EV_SB_Handling(pI2C_Handle);
	}

	if (((I2C_SR1_cache & I2C_SR1_ADDR) != 0x0U ) && ((I2C_CR2_cache & I2C_CR2_ITEVTEN) != 0x0U)){
		I2C_EV_ADDR_Handling(pI2C_Handle);
	}

	if (((I2C_SR1_cache & I2C_SR1_TXE) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITEVTEN) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITBUFEN) != 0x0U)){
		I2C_EV_TXE_Handling(pI2C_Handle);
	}

	if (((I2C_SR1_cache & I2C_SR1_RXNE) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITEVTEN) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITBUFEN) != 0x0U)){
		I2C_EV_RXNE_Handling(pI2C_Handle);
	}

	if (((I2C_SR1_cache & I2C_SR1_BTF) != 0x0U ) && ((I2C_CR2_cache & I2C_CR2_ITEVTEN) != 0x0U)){
		I2C_EV_BTF_Handling(pI2C_Handle);
	}
}

void I2C_ER_IRQHandling(I2C_Handle_t *pI2C_Handle){

	uint32_t I2C_SR1_cache = pI2C_Handle->pI2Cx->SR1;

	uint32_t I2C_CR2_cache = pI2C_Handle->pI2Cx->CR2;

	if (((I2C_SR1_cache & I2C_SR1_BERR) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_BERR;
		I2C_Callback(pI2C_Handle, I2C_EVENT_BERR);
	}

	if (((I2C_SR1_cache & I2C_SR1_ARLO) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_ARLO;
		I2C_Callback(pI2C_Handle, I2C_EVENT_ARLO);
	}

	if (((I2C_SR1_cache & I2C_SR1_AF) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_AF;
		I2C_Callback(pI2C_Handle, I2C_EVENT_AF);
	}

	if (((I2C_SR1_cache & I2C_SR1_OVR) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_OVR;
		I2C_Callback(pI2C_Handle, I2C_EVENT_OVR);
	}

	if (((I2C_SR1_cache & I2C_SR1_PECERR) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_PECERR;
		I2C_Callback(pI2C_Handle, I2C_EVENT_PECERR);
	}

	if (((I2C_SR1_cache & I2C_SR1_TIMEOUT) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_TIMEOUT;
		I2C_Callback(pI2C_Handle, I2C_EVENT_TIMEOUT);
	}

	if (((I2C_SR1_cache & I2C_SR1_SMBALERT) != 0x0U) && ((I2C_CR2_cache & I2C_CR2_ITERREN) != 0x0U)){
		pI2C_Handle->pI2Cx->SR1 &= ~I2C_SR1_SMBALERT;
		I2C_Callback(pI2C_Handle, I2C_EVENT_SMBALERT);
	}
}

void I2C_CloseTransmit(I2C_Handle_t *pI2C_Handle){
	pI2C_Handle->pTXBuffer = NULL;
	pI2C_Handle->TXLen = 0;

	pI2C_Handle->pI2Cx->CR2 &= ~I2C_CR2_ITERREN;
	pI2C_Handle->pI2Cx->CR2 &= ~I2C_CR2_ITEVTEN;
	pI2C_Handle->pI2Cx->CR2 &= ~I2C_CR2_ITBUFEN;

	pI2C_Handle->TXRXState = I2C_READY;
}

void I2C_CloseReceive(I2C_Handle_t *pI2C_Handle){
	pI2C_Handle->pRXBuffer = NULL;
	pI2C_Handle->RXLen = 0;
	pI2C_Handle->RXLenInitial = 0;

	I2C_POSCtrl(pI2C_Handle, DISABLE);
	I2C_ACKCtrl(pI2C_Handle, ENABLE);

	pI2C_Handle->pI2Cx->CR2 &= ~I2C_CR2_ITERREN;
	pI2C_Handle->pI2Cx->CR2 &= ~I2C_CR2_ITEVTEN;
	pI2C_Handle->pI2Cx->CR2 &= ~I2C_CR2_ITBUFEN;

	pI2C_Handle->TXRXState = I2C_READY;
}


__attribute__ ((weak)) void I2C_Callback (I2C_Handle_t *pI2C_Handle, uint8_t I2C_Event){}

