#include "Msg.h"

static MSG_FIFO_T myMsg;

void vMsgInit(void)
{
    myMsg.u8Read = 0U;
    myMsg.u8Write = 0U;
    myMsg.u8MsgCount = 0U;
}

/* 入队：UART 中断和 TIM6 中断共用，使用 PRIMASK 保存/恢复 */
void vPutMsg(MSGTypeDef _MsgType, uint32_t _u32MsgData)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();

    if (myMsg.u8MsgCount >= MSG_FIFO_SIZE)
    {
        __set_PRIMASK(primask);
        return;
    }

    myMsg.Buf[myMsg.u8Write].MsgType = _MsgType;
    myMsg.Buf[myMsg.u8Write].MsgData = _u32MsgData;

    myMsg.u8Write++;
    if (myMsg.u8Write >= MSG_FIFO_SIZE)
    {
        myMsg.u8Write = 0U;
    }
    myMsg.u8MsgCount++;

    __set_PRIMASK(primask);
}

/* 出队：队列空时返回 MSG_NONE */
void vGetMsg(MSG_T *_pMsg)
{
    uint32_t primask = __get_PRIMASK();

    __disable_irq();

    if (myMsg.u8MsgCount == 0U)
    {
        _pMsg->MsgType = MSG_NONE;
        _pMsg->MsgData = 0U;
        __set_PRIMASK(primask);
        return;
    }

    _pMsg->MsgType = myMsg.Buf[myMsg.u8Read].MsgType;
    _pMsg->MsgData = myMsg.Buf[myMsg.u8Read].MsgData;

    myMsg.u8Read++;
    if (myMsg.u8Read >= MSG_FIFO_SIZE)
    {
        myMsg.u8Read = 0U;
    }
    myMsg.u8MsgCount--;

    __set_PRIMASK(primask);
}
