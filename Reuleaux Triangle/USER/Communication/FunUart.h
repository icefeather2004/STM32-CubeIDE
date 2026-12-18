#ifndef __FUNUART_H
#define __FUNUART_H

#include "main.h"

#define RX_BUFFER_SIZE 128

extern uint8_t u8RxBuffer[RX_BUFFER_SIZE];

HAL_StatusTypeDef vFunUartReceiveInit(void);
void vFunUartSendByte(uint8_t byte);
void vFunUartSendString(char *str);
HAL_StatusTypeDef vFunUartSendBuffer(const uint8_t *buf, uint16_t len);

#endif
