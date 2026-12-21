#ifndef INC_STM32F407VGTX_I2C_DRIVER_H_
#define INC_STM32F407VGTX_I2C_DRIVER_H_

#include "stm32f407VGTx.h"

#define I2C_SR1_SB 					(0x1U << 0)
#define I2C_SR1_ADDR				(0x1U << 1)
#define I2C_SR1_BTF					(0x1U << 2)
#define I2C_SR1_RXNE 				(0x1U << 6)
#define I2C_SR1_TXE 				(0x1U << 7)
#define I2C_SR1_BERR 				(0x1U << 8)
#define I2C_SR1_ARLO 				(0x1U << 9)
#define I2C_SR1_AF 					(0x1U << 10)
#define I2C_SR1_OVR 				(0x1U << 11)
#define I2C_SR1_PECERR 				(0x1U << 12)
#define I2C_SR1_TIMEOUT				(0x1U << 14)
#define I2C_SR1_SMBALERT			(0x1U << 15)

#define I2C_CR1_PE					(0x1U << 0)
#define I2C_CR1_START				(0x1U << 8)
#define I2C_CR1_STOP				(0x1U << 9)
#define I2C_CR1_ACK					(0x1U << 10)
#define I2C_CR1_POS					(0x1U << 11)

#define I2C_CR2_ITERREN				(0x1U << 8)
#define I2C_CR2_ITEVTEN				(0x1U << 9)
#define I2C_CR2_ITBUFEN				(0x1U << 10)

#define I2C_CCR_F_S					(0x1U << 15)

typedef struct {
	uint32_t I2C_CLKSpeed;
	uint8_t I2C_OwnAddr;
	uint8_t I2C_FMDutyCycle;
}I2C_Config_t;

typedef struct {
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
	uint8_t* pTXBuffer;
	uint8_t* pRXBuffer;
	uint32_t TXLen;
	uint32_t RXLen;
	uint32_t RXLenInitial;
	uint8_t TXRXState;
	uint8_t DevAddr;
	uint8_t Sr;
}I2C_Handle_t;

typedef enum {
	I2C_WRITE =0,
	I2C_READ
}I2C_RW_MODES_t;

typedef enum {
	I2C_READY = 0,
	I2C_BUSY_TX,
	I2C_BUSY_RX
}I2C_BUSY_STATES_t;

typedef enum{
	I2C_EVENT_TX_COMPLETE = 0,
	I2C_EVENT_RX_COMPLETE,
	I2C_EVENT_BERR,
	I2C_EVENT_ARLO,
	I2C_EVENT_AF,
	I2C_EVENT_OVR,
	I2C_EVENT_PECERR,
	I2C_EVENT_TIMEOUT,
	I2C_EVENT_SMBALERT
}I2C_EVENT_t;


void I2C_PCLK_CTRL(I2C_Handle_t *pI2C_Handle, uint8_t EnableState);
void I2C_PCTRL (I2C_Handle_t *pI2C_Handle, uint8_t EnableState);

void I2C_Init(I2C_Handle_t *pI2C_Handle);
void I2C_DeInit(I2C_Handle_t *pI2C_Handle);
void I2C_ACKCtrl(I2C_Handle_t *pI2C_Handle, uint8_t EnableState);
void I2C_POSCtrl(I2C_Handle_t *pI2C_Handle, uint8_t EnableState);
void I2C_MasterTransmit(I2C_Handle_t *pI2C_Handle, uint8_t *TXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr);
void I2C_MasterReceive(I2C_Handle_t *pI2C_Handle, uint8_t *RXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr);

void I2C_MasterTransmitIT(I2C_Handle_t *pI2C_Handle, uint8_t *TXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr);
void I2C_MasterReceiveIT(I2C_Handle_t *pI2C_Handle, uint8_t *RXBuffer, uint32_t Len, uint8_t DevAddr, uint8_t Sr);

void I2C_CloseTransmit(I2C_Handle_t *pI2C_Handle);
void I2C_CloseReceive(I2C_Handle_t *pI2C_Handle);

uint8_t I2C_GetFlagStatus(I2C_Handle_t *pI2C_Handle, uint32_t FlagMask);


void I2C_IRQEnable(uint8_t IRQ_Number);
void I2C_IRQDisable(uint8_t IRQ_Number);
void I2C_IRQ_PriorityConfig(uint8_t IRQ_Number, uint8_t IRQ_Priority);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2C_Handle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2C_Handle);



void I2C_Callback (I2C_Handle_t *pI2C_Handle, uint8_t I2C_Event);


#endif

