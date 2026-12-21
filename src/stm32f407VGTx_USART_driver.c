#include "stm32f407VGTx_USART_driver.h"

void USART_PCLK_Ctrl(USART_Handle_t* pUSART_Handle, uint8_t EnableState){

	if(EnableState == ENABLE){
		if(pUSART_Handle->pUSARTx == USART1){
			USART1_PCLK_EN();
		}else if (pUSART_Handle->pUSARTx == USART2){
			USART2_PCLK_EN();
		}else if (pUSART_Handle->pUSARTx == USART3){
			USART3_PCLK_EN();
		}else if (pUSART_Handle->pUSARTx == USART6){
			USART6_PCLK_EN();
		}
	}else if (EnableState == DISABLE){
		if(pUSART_Handle->pUSARTx == USART1){
			USART1_PCLK_DI();
		}else if (pUSART_Handle->pUSARTx == USART2){
			USART2_PCLK_DI();
		}else if (pUSART_Handle->pUSARTx == USART3){
			USART3_PCLK_DI();
		}else if (pUSART_Handle->pUSARTx == USART6){
			USART6_PCLK_DI();
		}
	}

}

void USART_PCTRL(USART_Handle_t* pUSART_Handle, uint8_t EnableState){
	if(EnableState == ENABLE){
		pUSART_Handle->pUSARTx->CR1 |= USART_CR1_UE;
	}else if (EnableState == DISABLE){
		pUSART_Handle->pUSARTx->CR1 &= ~USART_CR1_UE;
	}
}

void USART_Init(USART_Handle_t* pUSART_Handle){

	uint32_t tempreg = 0;

	USART_PCLK_Ctrl(pUSART_handle, ENABLE);

	if(pUSART_Handle->USART_config.USART_Mode == USART_TX){
		tempreg |= USART_CR1_TE;
	}else if(pUSART_Handle->USART_config.USART_Mode == USART_RX){
		tempreg |= USART_CR1_RE;
	}else if(pUSART_Handle->USART_config.USART_Mode == USART_TXRX){
		tempreg |= (USART_CR1_TE | USART_CR1_RE);
	}

	tempreg |= pUSART_Handle->USART_config.USART_WordLength << 12;
	tempreg |= pUSART_Handle->USART_config.USART_OverSampling << 15;

	if(pUSART_Handle->USART_config.USART_Parity == EVEN_PARITY){
		tempreg |= USART_CR1_PCE;
	}else if(pUSART_Handle->USART_config.USART_Parity == ODD_PARITY){
		tempreg |= USART_CR1_PCE;
		tempreg |= USART_CR1_PS;
	}

	pUSART_Handle->pUSARTx->CR1 = tempreg;

	tempreg = 0;

	tempreg |= pUSART_Handle->USART_config.USART_StopBits << 12;
	pUSART_Handle->pUSARTx->CR2 = tempreg;

	tempreg = 0;

	if(pUSART_Handle->USART_config.USART_HwFlowCtrl == CTS_EN){
		tempreg |= USART_CR3_CTSE;
	}else if(pUSART_Handle->USART_config.USART_HwFlowCtrl == RTS_EN){
		tempreg |= USART_CR3_RTSE;
	}else if(pUSART_Handle->USART_config.USART_HwFlowCtrl == CTS_RTS_EN){
		tempreg |= USART_CR3_CTSE;
		tempreg |= USART_CR3_RTSE;
	}

	pUSART_Handle->pUSARTx->CR3 = tempreg;

}
void USART_DeInit(USART_Handle_t* pUSART_Handle){
	if(pUSART_Handle->pUSARTx == USART1){
		USART1_RST();
	}else if (pUSART_Handle->pUSARTx == USART2){
		USART2_RST();
	}else if (pUSART_Handle->pUSARTx == USART3){
		USART3_RST();
	}else if (pUSART_Handle->pUSARTx == USART6){
		USART6_RST();
	}
}


uint8_t USART_GetFlagStatus(USART_Handle_t* pUSART_Handle, uint32_t FlagMask){
	return ((pUSART_Handle->pUSARTx->SR & FlagMask) == FlagMask);
}


void USART_Transmit(USART_Handle_t* pUSART_Handle, uint8_t* pTXBuffer, uint32_t TXLen){

	while( TXLen > 0){
		while ( !USART_GetFlagStatus(pUSART_Handle, USART_SR_TXE));

		pUSART_Handle->pUSARTx->DR = *pTXBuffer;
		pTXBuffer += 1;
		TXLen -= 1;
	}
}

void USART_Receive(USART_Handle_t* pUSART_Handle, uint8_t* pRXBuffer, uint32_t RXLen){
	while( RXLen > 0){
		while ( !USART_GetFlagStatus(pUSART_Handle, USART_SR_RXNE));

		*pRXBuffer = (uint8_t)(pUSART_Handle->pUSARTx->DR);
		pRXBuffer += 1;
		RXLen -= 1;
	}
}

void USART_TransmitReceive(USART_Handle_t* pUSART_Handle, uint8_t* pTXBuffer, uint8_t* pRXBuffer, uint32_t TXLen, uint32_t RXLen){
	while ( TXLen > 0 || RXLen > 0){
		if (TXLen > 0){
			while ( !USART_GetFlagStatus(pUSART_Handle, USART_SR_TXE));

			pUSART_Handle->pUSARTx->DR = *pTXBuffer;
			pTXBuffer += 1;
			TXLen -= 1;
		}

		if(RXLen > 0){
			while ( !USART_GetFlagStatus(pUSART_Handle, USART_SR_RXNE));

			*pRXBuffer = (uint8_t)(pUSART_Handle->pUSARTx->DR);
			pRXBuffer += 1;
			RXLen -= 1;
		}
	}
}


void USART_TransmitIT(USART_Handle_t* pUSART_Handle, uint16_t* pTXBuffer, uint32_t TXLen);
void USART_ReceiveIT(USART_Handle_t* pUSART_Handle, uint16_t* PRXBuffer, uint32_t RXLen);
void USART_TransmitReceiveIT(USART_Handle_t* pUSART_Handle, uint16_t* pTXBuffer, uint16_t* pRXBuffer, uint32_t TXLen, uint32_t RXLen);

void USART_CloseTransfer(USART_Handle_t* pUSART_Handle);



void USART_IRQ_Enable(uint8_t IRQNum);
void USART_IRQ_Disable(uint8_t IRQNum);
void USART_IRQ_PriorityConfig(uint8_t* IRQNum, uint8_t IRQPriority);

void USART_IRQ_Handling(USART_Handle_t* pUSART_Handle);

void USART_Callback(USART_Handle_t* pUSART_Handle, uint8_t USART_Event);
