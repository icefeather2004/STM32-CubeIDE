#ifndef __MSG_H
#define __MSG_H

#include "main.h"

#define MSG_FIFO_SIZE 10

/* 消息类型 */
typedef enum
{
    MSG_NONE = 0,
    MSG_KEYPRESS,
    MSG_KEY_SHORT_RELEASE,
    MSG_KEY_LONG_HOLD,
    MSG_KEY_LONG_RELEASE,
    MSG_UART_RECIEVE_FRAME,
    MSG_UART_RECIEVE_LINE,
    MSG_UPDATA_TEMP,
} MSGTypeDef;

/* 一条消息：只存类型和一个 32 位附加数据 */
typedef struct
{
    MSGTypeDef MsgType;
    uint32_t MsgData;
} MSG_T;

/* 消息 FIFO */
typedef struct
{
    MSG_T Buf[MSG_FIFO_SIZE];
    uint8_t u8Read;
    uint8_t u8Write;
    uint8_t u8MsgCount;
} MSG_FIFO_T;

void vMsgInit(void);
void vPutMsg(MSGTypeDef _MsgType, uint32_t _MsgData);
void vGetMsg(MSG_T *_pMsg);

#endif
