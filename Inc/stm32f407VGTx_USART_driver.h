
#ifndef INC_STM32F407VGTX_USART_DRIVER_H_
#define INC_STM32F407VGTX_USART_DRIVER_H_

#include "stm32f407VGTx.h"



#define USART_CR1_RE		(0x1U << 2)
#define USART_CR1_TE 		(0x1U << 3)
#define USART_CR1_PS		(0x1U << 9)
#define USART_CR1_PCE		(0x1U << 10)
#define USART_CR1_M 		(0x1U << 12)
#define USART_CR1_UE 		(0x1U << 13)
#define USART_CR1_OVER8		(0x1U << 15)
#define USART_CR3_RTSE 		(0x1U << 8)
#define USART_CR3_CTSE		(0x1U << 9)

#define USART_SR_RXNE		(0x1U << 5)
#define USART_SR_TXE		(0x1U << 7)


typedef enum {
	USART_TX = 0,
	USART_RX,
	USART_TXRX
}USART_MODES_t;

typedef enum {
	NO_PARITY = 0,
	EVEN_PARITY,
	ODD_PARITY
}USART_PARITY_t;

typedef enum {
	BITS_8 = 0,
	BITS_9
}USART_WORDLENGTH_t;

typedef enum {
	STOPBITS_1 = 0,
	STOPBITS_0_5,
	STOPBITS_2,
	STOPBITS_1_5
}USART_STOPBITS_t;

typedef enum {
	OVERSAMPLING_16 = 0,
	OVERSAMPLING_8
}USART_OVERSAMPLING_t;

typedef enum {
	CTS_EN = 0,
	RTS_EN,
	CTS_RTS_EN
}USART_HWFLOWCTRL_t;



typedef struct {
	uint8_t USART_Mode;
	uint32_t USART_BaudRate;
	uint8_t USART_WordLength;
	uint8_t USART_StopBits;
	uint8_t USART_Parity;
	uint8_t USART_HwFlowCtrl;
	uint8_t USART_OverSampling;
}USART_Config_t;

typedef struct {
	USART_RegDef_t* pUSARTx;
	USART_Config_t USART_config;
	uint8_t* pRXBuffer;
	uint8_t* pTXBuffer;
	uint32_t RXLen;
	uint32_t TXLen;
	uint8_t TXRXState;
}USART_Handle_t;

void USART_PCLK_Ctrl(USART_Handle_t* pUSART_Handle, uint8_t EnableState);
void USART_PCTRL(USART_Handle_t* pUSART_Handle, uint8_t EnableState);

void USART_Init(USART_Handle_t* pUSART_Handle);
void USART_DeInit(USART_Handle_t* pUSART_Handle);

void USART_Transmit(USART_Handle_t* pUSART_Handle, uint16_t* pTXBuffer, uint32_t TXLen);
void USART_Receive(USART_Handle_t* pUSART_Handle, uint16_t* PRXBuffer, uint32_t RXLen);
void USART_TransmitReceive(USART_Handle_t* pUSART_Handle, uint16_t* pTXBuffer, uint16_t* pRXBuffer, uint32_t TXLen, uint32_t RXLen);

void USART_TransmitIT(USART_Handle_t* pUSART_Handle, uint16_t* pTXBuffer, uint32_t TXLen);
void USART_ReceiveIT(USART_Handle_t* pUSART_Handle, uint16_t* PRXBuffer, uint32_t RXLen);
void USART_TransmitReceiveIT(USART_Handle_t* pUSART_Handle, uint16_t* pTXBuffer, uint16_t* pRXBuffer, uint32_t TXLen, uint32_t RXLen);

void USART_CloseTransfer(USART_Handle_t* pUSART_Handle);

uint8_t USART_GetFlagStatus(USART_Handle_t* pUSART_Handle, uint32_t FlagMask);

void USART_IRQ_Enable(uint8_t IRQNum);
void USART_IRQ_Disable(uint8_t IRQNum);
void USART_IRQ_PriorityConfig(uint8_t* IRQNum, uint8_t IRQPriority);

void USART_IRQ_Handling(USART_Handle_t* pUSART_Handle);

void USART_Callback(USART_Handle_t* pUSART_Handle, uint8_t USART_Event);
























#endif
