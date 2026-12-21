/*
 * stm32f407VGTx_SPI_driver.c
 *
 *  Created on: Aug. 29, 2026
 *      Author: harri
 */

#include "stm32f407VGTx_SPI_driver.h"

static void SPI_TXE_Interrupt_Handle (SPI_Handle_t *pSPI_Handle);
static void SPI_RXNE_Interrupt_Handle (SPI_Handle_t *pSPI_Handle);
static void SPI_OVR_Interrupt_Handle (SPI_Handle_t *pSPI_Handle);


void SPI_PCLK_CTRL(SPI_Handle_t *pSPI_Handle, uint8_t EnableState)
{
	if(EnableState == ENABLE){
		if (pSPI_Handle->pSPIx == SPI1){
			SPI1_PCLK_EN();
		}else if (pSPI_Handle->pSPIx == SPI2){
			SPI2_PCLK_EN();
		}else if (pSPI_Handle->pSPIx == SPI3){
			SPI3_PCLK_EN();
		}
	} else if (EnableState == DISABLE){
		if (pSPI_Handle->pSPIx == SPI1){
			SPI1_PCLK_DI();
		}else if (pSPI_Handle->pSPIx == SPI2){
			SPI2_PCLK_DI();
		}else if (pSPI_Handle->pSPIx == SPI3){
			SPI3_PCLK_DI();
		}
	}

}

void SPI_PCTRL(SPI_Handle_t *pSPI_Handle, uint8_t EnableState){
	if(EnableState == ENABLE){
		pSPI_Handle->pSPIx->CR1 |= (0x1U << 6);
	} else if (EnableState == DISABLE){
		pSPI_Handle->pSPIx->CR1 &= ~(0x1U << 6);
	}
}


void SPI_init(SPI_Handle_t *pSPI_Handle){

	SPI_PCLK_CTRL(pSPI_Handle, ENABLE);

	uint32_t CR1_tempReg = 0;

	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_Mode & 0x1U) << 2);

	if (pSPI_Handle->SPIConfig.SPI_BusConfig == 0){
		CR1_tempReg &= ~(0x1U << 15);
		CR1_tempReg &= ~(0x1U << 10);
	}else if (pSPI_Handle->SPIConfig.SPI_BusConfig ==1){
		CR1_tempReg |= (0x1U << 15);
	}else if (pSPI_Handle->SPIConfig.SPI_BusConfig == 2){
		CR1_tempReg &= ~(0x1U << 15);
		CR1_tempReg |= (0x1U << 10);
	}

	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_SCLKConfig & 0x7U) << 3);
	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_DFF & 0x1U) << 11);
	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_CPOL & 0x1U) << 1);
	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_CPHA & 0x1U) << 0);
	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_SSM & 0x1U) << 9);
	CR1_tempReg |= ((pSPI_Handle->SPIConfig.SPI_SSI & 0x1U) << 8);

	pSPI_Handle->pSPIx->CR1 = (CR1_tempReg);

	pSPI_Handle->pSPIx->CR2 = ((pSPI_Handle->SPIConfig.SPI_SSOE & 0x1U) << 2);
}

void SPI_DeInit(SPI_Handle_t *pSPI_Handle){
	if(pSPI_Handle->pSPIx == SPI1){
		SPI1_RST();
	}else if (pSPI_Handle->pSPIx == SPI2){
		SPI2_RST();
	}else if (pSPI_Handle->pSPIx == SPI3){
		SPI3_RST();
	}
}

uint8_t SPI_GetFlagStatus (SPI_Handle_t *pSPI_Handle, uint32_t FlagMask){


	return (FlagMask == (pSPI_Handle->pSPIx->SR & FlagMask));
}

void SPI_SendData (SPI_Handle_t *pSPI_Handle, uint8_t *pTXBuffer, uint32_t Len){


	while(Len>0){

		while ( !SPI_GetFlagStatus (pSPI_Handle, (0x1U << 1)));

		if ((pSPI_Handle->pSPIx->CR1 & (0x1U << 11)) != 0){
			pSPI_Handle->pSPIx->DR = *((uint16_t*)pTXBuffer);
			Len -= 2;
			pTXBuffer += 2;
		} else {
			pSPI_Handle->pSPIx->DR = *pTXBuffer;
			Len -= 1;
			pTXBuffer +=1;
		}
	}
}

void SPI_ReceiveData (SPI_Handle_t *pSPI_Handle, uint8_t *pRXBuffer, uint32_t Len){

	while (Len >0){

		while ( !SPI_GetFlagStatus (pSPI_Handle, (0x1U << 0)));

		if (pSPI_Handle->pSPIx-> CR1 & (0x1U << 11)){
			*((uint16_t*) pRXBuffer) = pSPI_Handle->pSPIx->DR;
			Len -= 2;
			pRXBuffer += 2;
		}else {
			*pRXBuffer = (uint8_t)(pSPI_Handle->pSPIx->DR);
			Len -= 1;
			pRXBuffer += 1;
		}
	}
}

void SPI_SendDataIT (SPI_Handle_t *pSPI_Handle, uint8_t *pTXBuffer, uint32_t Len){

	if (pSPI_Handle->TXRXState != SPI_READY){
		return;
	}

		pSPI_Handle->pTXBuffer = pTXBuffer;
		pSPI_Handle->TXLen = Len;
		pSPI_Handle->pSPIx->CR2 |= (0x1U << 7);
		pSPI_Handle->TXRXState = SPI_BUSY_TX;
}

void SPI_ReceiveDataIT (SPI_Handle_t *pSPI_Handle, uint8_t *pRXBuffer, uint32_t Len){

	if (pSPI_Handle->TXRXState != SPI_READY){
		return;
	}

		pSPI_Handle->pRXBuffer = pRXBuffer;
		pSPI_Handle->RXLen = Len;
		pSPI_Handle->pSPIx->CR2 |= (0x1U << 6);
		pSPI_Handle->TXRXState = SPI_BUSY_RX;

}

void SPI_IRQEnable (uint8_t IRQNum){
	uint8_t ISERIndex = IRQNum /32;
	uint8_t ISEROffset = IRQNum %32;
	NVIC_ISER[ISERIndex] = 0x1U << ISEROffset;
}

void SPI_IRQDisable (uint8_t IRQNum){
	uint8_t ICERIndex = IRQNum /32;
	uint8_t ICEROffset = IRQNum %32;
	NVIC_ICER[ICERIndex] = 0x1U << ICEROffset;
}

void SPI_IQRPriorityConfig(uint8_t IRQNum, uint8_t IRQPriority){

	uint8_t IPRIndex = IRQNum/4;
	uint8_t IPROffset = (((IRQNum % 4)*8) + 4);

	NVIC_IPR[IPRIndex] &= ~(0xFU << IPROffset);
	NVIC_IPR[IPRIndex] |= ((IRQPriority & 0xFU) << IPROffset);
}

void SPI_IRQHandling (SPI_Handle_t *pSPI_Handle){

	if( (pSPI_Handle->pSPIx->SR & SR_TXE_MASK) && (pSPI_Handle->pSPIx->CR2 & CR2_TXEIE_MASK)){
		SPI_TXE_Interrupt_Handle (pSPI_Handle);
	}

	if ((pSPI_Handle->pSPIx->SR & SR_RXNE_MASK) && (pSPI_Handle->pSPIx->CR2 & CR2_RXNEIE_MASK)){
		SPI_RXNE_Interrupt_Handle (pSPI_Handle);
	}

	if((pSPI_Handle->pSPIx->SR & SR_OVR_MASK) && (pSPI_Handle->pSPIx->CR2 & CR2_ERRIE_MASK)){
		SPI_OVR_Interrupt_Handle (pSPI_Handle);
	}
}

static void SPI_TXE_Interrupt_Handle (SPI_Handle_t *pSPI_Handle){

	if(pSPI_Handle->pSPIx->CR1 & (0x1U << 11)){
		pSPI_Handle->pSPIx->DR = *((uint16_t*)(pSPI_Handle->pTXBuffer));
		pSPI_Handle->pTXBuffer += 2;
		pSPI_Handle->TXLen -= 2;
	}else {
		pSPI_Handle->pSPIx->DR = *(pSPI_Handle->pTXBuffer);
		pSPI_Handle->pTXBuffer += 1;
		pSPI_Handle->TXLen -= 1;
	}

	if(pSPI_Handle->TXLen == 0x0U){
		SPI_CloseTransmission(pSPI_Handle);
		SPI_Callback(pSPI_Handle, SPI_EVENT_TX_COMPLETE);
	}
}

static void SPI_RXNE_Interrupt_Handle (SPI_Handle_t *pSPI_Handle){

	if((pSPI_Handle->pSPIx->CR1) & (0x1U << 11)){
		*((uint16_t*)(pSPI_Handle->pRXBuffer)) = pSPI_Handle->pSPIx->DR;
		pSPI_Handle->pRXBuffer += 2;
		pSPI_Handle->RXLen -= 2;
	}else {
		*(pSPI_Handle->pRXBuffer) = (uint8_t)(pSPI_Handle->pSPIx->DR);
		pSPI_Handle->pRXBuffer += 1;
		pSPI_Handle->RXLen -= 1;
	}

	if(pSPI_Handle->RXLen == 0x0U){
		SPI_CloseReception(pSPI_Handle);
		SPI_Callback(pSPI_Handle, SPI_EVENT_RX_COMPLETE);
	}
}

static void SPI_OVR_Interrupt_Handle (SPI_Handle_t *pSPI_Handle){
	uint32_t dummy_ready = 0;
	if(pSPI_Handle->TXRXState == SPI_READY){
		dummy_ready = pSPI_Handle->pSPIx->DR;
		dummy_ready = pSPI_Handle->pSPIx->SR;
	}
	(void)dummy_ready;
	SPI_Callback(pSPI_Handle, SPI_EVENT_OVR);
}

void SPI_CloseTransmission (SPI_Handle_t *pSPI_Handle){
	pSPI_Handle->pSPIx->CR2 &= ~(0x1U << 7);
	pSPI_Handle->TXLen = 0;
	pSPI_Handle->pTXBuffer = NULL;
	pSPI_Handle->TXRXState = SPI_READY;
}

void SPI_CloseReception (SPI_Handle_t *pSPI_Handle){
	pSPI_Handle->pSPIx->CR2 &= ~(0x1U << 6);
	pSPI_Handle->RXLen = 0;
	pSPI_Handle->pRXBuffer = NULL;
	pSPI_Handle->TXRXState = SPI_READY;
}

__attribute__((weak)) void SPI_Callback(SPI_Handle_t *pSPIHandle,uint8_t SPI_Event){}

