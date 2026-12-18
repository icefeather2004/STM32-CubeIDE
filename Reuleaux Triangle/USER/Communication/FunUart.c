#include "FunUart.h"
#include "usart.h"
#include <string.h>

/* 串口接收缓冲区：FunUart 只负责搬运，协议解析在 UART.c 中完成 */
uint8_t u8RxBuffer[RX_BUFFER_SIZE];

/* 启动空闲中断接收（IDLE 模式） */
HAL_StatusTypeDef vFunUartReceiveInit(void)
{
    return HAL_UARTEx_ReceiveToIdle_IT(&huart2, u8RxBuffer, RX_BUFFER_SIZE);
}

/* 发送单字节：保留接口，实际协议层使用 vFunUartSendBuffer */
void vFunUartSendByte(uint8_t byte)
{
    static uint8_t tx_byte;

    if (huart2.gState != HAL_UART_STATE_READY)
    {
        return;
    }
    tx_byte = byte;
    HAL_UART_Transmit_IT(&huart2, &tx_byte, 1U);
}

/* 发送字符串：保留接口，调用者必须保证字符串生命周期 */
void vFunUartSendString(char *str)
{
    uint16_t len;

    if (huart2.gState != HAL_UART_STATE_READY)
    {
        return;
    }
    len = (uint16_t)strlen(str);
    if (len == 0U)
    {
        return;
    }
    HAL_UART_Transmit_IT(&huart2, (uint8_t *)str, len);
}

/* 发送任意缓冲区：JustFloat 帧使用此接口 */
HAL_StatusTypeDef vFunUartSendBuffer(const uint8_t *buf, uint16_t len)
{
    if (huart2.gState != HAL_UART_STATE_READY)
    {
        return HAL_BUSY;
    }
    return HAL_UART_Transmit_IT(&huart2, (uint8_t *)buf, len);
}
