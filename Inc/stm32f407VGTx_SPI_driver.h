/*
 * stm32f407VGTx_SPI_driver.h
 *
 *  Created on: Aug. 29, 2026
 *      Author: harri
 */

#ifndef INC_STM32F407VGTX_SPI_DRIVER_H_
#define INC_STM32F407VGTX_SPI_DRIVER_H_

#include "stm32f407VGTx.h"

typedef struct{
	uint8_t SPI_Mode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SCLKConfig;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;
	uint8_t SPI_SSI;
	uint8_t SPI_SSOE;
}SPI_Config_t;

typedef struct{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
	uint8_t *pTXBuffer;
	uint8_t *pRXBuffer;
	uint32_t TXLen;
	uint32_t RXLen;
	uint8_t TXRXState;
}SPI_Handle_t;

typedef enum{
	SPI_FULL_DUPLEX=0,
	SPI_HALF_DUPLEX,
	SPI_RX_ONLY
}SPI_BUS_CONFIG_MODES_t;

typedef enum{
	SPI_READY = 0,
	SPI_BUSY_TX,
	SPI_BUSY_RX,
	SPI_BUSY_TX_RX
}SPI_BUSY_STATES_t;

typedef enum{
	SPI_EVENT_TX_COMPLETE = 0,
	SPI_EVENT_RX_COMPLETE,
	SPI_EVENT_OVR
}SPI_EVENT_t;

#define SR_TXE_MASK (0x1U << 1)
#define SR_RXNE_MASK (0x1U << 0)
#define SR_OVR_MASK (0x1U << 6)

#define CR2_TXEIE_MASK (0x1U <<7 )
#define CR2_RXNEIE_MASK (0x1U << 6)
#define CR2_ERRIE_MASK (0x1U << 5)

void SPI_PCLK_CTRL(SPI_Handle_t *pSPI_Handle, uint8_t EnableState);
void SPI_PCTRL(SPI_Handle_t *pSPI_Handle, uint8_t EnableState);


void SPI_init(SPI_Handle_t *pSPI_Handle);

void SPI_DeInit(SPI_Handle_t *pSPI_Handle);

uint8_t SPI_GetFlagStatus (SPI_Handle_t *pSPI_Handle, uint32_t FlagMask);

void SPI_SendData (SPI_Handle_t *pSPI_Handle, uint8_t *pTXBuffer, uint32_t Len);
void SPI_ReceiveData (SPI_Handle_t *pSPI_Handle, uint8_t *pRXBuffer, uint32_t Len);

void SPI_SendDataIT (SPI_Handle_t *pSPI_Handle, uint8_t *pTXBuffer, uint32_t Len);
void SPI_ReceiveDataIT (SPI_Handle_t *pSPI_Handle, uint8_t *pRXBuffer, uint32_t Len);

void SPI_IRQEnable (uint8_t IRQNum);
void SPI_IRQDisable (uint8_t IRQNum);
void SPI_IRQPriorityConfig (uint8_t IRQNum, uint8_t IRQPriority);
void SPI_IRQHandling (SPI_Handle_t *pSPI_Handle);

void SPI_CloseTransmission (SPI_Handle_t *pSPI_Handle);
void SPI_CloseReception (SPI_Handle_t *pSPI_Handle);


void SPI_Callback(SPI_Handle_t *pSPIHandle,uint8_t SPI_Event);

#endif /* INC_STM32F407VGTX_SPI_DRIVER_H_ */
