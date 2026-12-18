/*
 * UART.c
 *
 * VOFA+ 通信模块（自包含）
 *
 * 组成：
 *   1. TIM6 1kHz 时基（构造函数自启动，不依赖 main）；
 *   2. 每 20ms 发送一帧 JustFloat（50Hz）；
 *   3. USART2 IDLE 中断接收 VOFA+ 文本命令；
 *   4. 解析 VKP/VKI/VKD/SKP/SKI/SKD/MID 并直接更新 PID 结构体。
 *
 * 注意：
 *   - 本文件不修改 Communication 目录以外的任何文件；
 *   - 删除 Communication 文件夹后，TIM6 不再启动，串口回调/协议代码一起消失；
 *     项目原有 USART2 初始化仍在，但没有接收/发送动作，不影响其他功能。
 *   - 使用 TIM6_DAC_IRQHandler（项目当前未使用 TIM6/DAC）。
 */

#include "UART.h"
#include "FunUart.h"
#include "Msg.h"
#include "usart.h"
#include "../PID/pidClosedLoop.h"
#include "../ControlLogic/Control.h"

#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* pidClosedLoop.c 中定义的机械平衡点，用于在线调整 */
extern float MidAngle;

#define CMD_SLOT_COUNT           4U
#define TELEMETRY_CHANNELS       UART_TELEMETRY_CHANNELS
#define TELEMETRY_PERIOD_TICKS   20U   /* 1kHz 时基 -> 50Hz */

static uint8_t  g_cmd_buf[CMD_SLOT_COUNT][RX_BUFFER_SIZE];
static volatile uint16_t g_cmd_len[CMD_SLOT_COUNT];
static volatile uint8_t  g_cmd_write = 0U;

static uint8_t  g_tx_buf[TELEMETRY_CHANNELS * 4U + 4U];
static volatile uint32_t g_tick = 0U;
static uint8_t g_comm_enabled = 0U;

static void UART_CommTick(void);
static void UART_Task(void);
static void UART_SendTelemetry(void);
static void UART_ParseCommand(const uint8_t *buf, uint16_t len);
static void UART_ApplyParam(const char *name, float value);
static float UART_Clamp(float v, float lo, float hi);

/*
 * 构造函数：在 main 之前启动 TIM6。
 * 此时系统时钟还是 HSI 16MHz，TIM6 先以低速运行；
 * SystemClock_Config 切到 170MHz 后自动变成 1kHz。
 * 在 huart2 初始化完成之前，中断服务函数只返回，不做任何串口操作。
 */
__attribute__((constructor))
static void UART_CommTimerInit(void)
{
    __HAL_RCC_TIM6_CLK_ENABLE();

    TIM6->PSC = 170U - 1U;     /* 170MHz / 170 = 1MHz */
    TIM6->ARR = 1000U - 1U;    /* 1MHz / 1000 = 1kHz */
    TIM6->EGR = TIM_EGR_UG;
    TIM6->SR  = 0U;
    TIM6->DIER = TIM_DIER_UIE;

    NVIC_SetPriority(TIM6_DAC_IRQn, 6U);
    NVIC_EnableIRQ(TIM6_DAC_IRQn);

    TIM6->CR1 = TIM_CR1_CEN;
}

/* TIM6 中断：1kHz 时基 */
void TIM6_DAC_IRQHandler(void)
{
    if ((TIM6->SR & TIM_SR_UIF) != 0U)
    {
        TIM6->SR &= ~TIM_SR_UIF;
        UART_CommTick();
    }
}

static void UART_CommTick(void)
{
    /* 电源关闭：停止串口发送/接收，避免 MCU 不断电时串口一直刷数据 */
    if (Power_Flag == 0U)
    {
        if (g_comm_enabled != 0U)
        {
            if (huart2.gState == HAL_UART_STATE_BUSY_TX)
            {
                (void)HAL_UART_AbortTransmit_IT(&huart2);
            }
            if (huart2.RxState != HAL_UART_STATE_READY)
            {
                /* 阻塞 abort，确保下次开机时 RxState 已经回到 READY */
                (void)HAL_UART_AbortReceive(&huart2);
            }

            vMsgInit();
            g_cmd_write = 0U;
            g_tick = 0U;
            g_comm_enabled = 0U;
        }
        return;
    }

    /* 电源开启，但 USART2 还没初始化完成 */
    if (huart2.Instance != USART2)
    {
        return;
    }
    if (huart2.gState != HAL_UART_STATE_READY)
    {
        return;
    }

    if (g_comm_enabled == 0U)
    {
        /* USART2 中断优先级降低到 5（项目原 MspInit 设成 0） */
        NVIC_SetPriority(USART2_IRQn, 5U);
        NVIC_EnableIRQ(USART2_IRQn);

        vMsgInit();
        g_cmd_write = 0U;
        if (vFunUartReceiveInit() == HAL_OK)
        {
            g_tick = 0U;
            g_comm_enabled = 1U;
        }
        else
        {
            /* HAL_BUSY: 不置 g_comm_enabled，下一 tick 自动重试 */
            return;
        }
    }
    else if (huart2.RxState == HAL_UART_STATE_READY)
    {
        /* 看门狗：接收中断如果被 abort/异常清掉，这里自动重新挂上 */
        (void)vFunUartReceiveInit();
    }

    g_tick++;
    if ((g_tick % TELEMETRY_PERIOD_TICKS) == 0U)
    {
        UART_Task();
    }
}

/* USART2 IDLE 接收完成回调（HAL 弱函数覆盖） */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART2)
    {
        /* 电源关闭时不接收、不重新挂接收 */
        if (Power_Flag == 0U)
        {
            return;
        }

        if ((Size > 0U) && (Size <= RX_BUFFER_SIZE))
        {
            uint8_t slot = g_cmd_write;

            memcpy(g_cmd_buf[slot], u8RxBuffer, Size);
            g_cmd_len[slot] = Size;
            g_cmd_write = (uint8_t)((slot + 1U) % CMD_SLOT_COUNT);

            vPutMsg(MSG_UART_RECIEVE_FRAME, slot);
        }

        /* 重新开启 IDLE 接收；失败时由 UART_CommTick 的看门狗重试 */
        (void)vFunUartReceiveInit();
    }
}

/* 50Hz 任务：处理命令 + 发送 JustFloat */
static void UART_Task(void)
{
    MSG_T msg;
    uint8_t i;

    /* 双重保护：电源关闭时不处理命令、不发送遥测 */
    if (Power_Flag == 0U)
    {
        return;
    }

    for (i = 0U; i < MSG_FIFO_SIZE; i++)
    {
        vGetMsg(&msg);
        if (msg.MsgType == MSG_NONE)
        {
            break;
        }

        if (msg.MsgType == MSG_UART_RECIEVE_FRAME)
        {
            uint8_t slot = (uint8_t)msg.MsgData;
            if (slot < CMD_SLOT_COUNT)
            {
                UART_ParseCommand(g_cmd_buf[slot], g_cmd_len[slot]);
            }
        }
    }

    UART_SendTelemetry();
}

static void UART_SendTelemetry(void)
{
    float ch[TELEMETRY_CHANNELS];
    uint16_t len;

    ch[0] = Vertical.Target;
    ch[1] = Vertical.Actual;
    ch[2] = (float)gyroz;
    ch[3] = Vertical.Out;
    ch[4] = (float)Velocity.ErrorCurr;
    ch[5] = Velocity.Out;
    ch[6] = Vertical.Kp;
    ch[7] = Vertical.Kd;
    ch[8] = Velocity.Kp;
    ch[9] = Velocity.Ki;

    memcpy(g_tx_buf, ch, sizeof(ch));
    len = (uint16_t)sizeof(ch);

    /* JustFloat 帧尾 */
    g_tx_buf[len++] = 0x00U;
    g_tx_buf[len++] = 0x00U;
    g_tx_buf[len++] = 0x80U;
    g_tx_buf[len++] = 0x7FU;

    (void)vFunUartSendBuffer(g_tx_buf, len);
}

/*
 * 命令解析：
 *   支持一条命令，或换行/逗号分隔的多条命令
 *   格式：VKP=1.2、SKI:0.01、MID=-90 等
 */
static void UART_ParseCommand(const uint8_t *buf, uint16_t len)
{
    char line[RX_BUFFER_SIZE + 1U];
    char *p;

    if (len > RX_BUFFER_SIZE)
    {
        len = RX_BUFFER_SIZE;
    }

    memcpy(line, buf, len);
    line[len] = '\0';

    p = line;
    while (*p != '\0')
    {
        char name[8];
        char *eq;
        char *end;
        float value;
        uint8_t k;

        while ((*p == ' ') || (*p == '\t') || (*p == '\r') || (*p == '\n') || (*p == ','))
        {
            p++;
        }
        if (*p == '\0')
        {
            break;
        }

        eq = strchr(p, '=');
        if (eq == NULL)
        {
            eq = strchr(p, ':');
        }
        if (eq == NULL)
        {
            break;
        }

        k = 0U;
        while ((p < eq) && (k < (sizeof(name) - 1U)))
        {
            if ((*p != ' ') && (*p != '\t'))
            {
                name[k++] = (char)toupper((unsigned char)*p);
            }
            p++;
        }
        name[k] = '\0';

        value = strtof(eq + 1, &end);
        if (end == (eq + 1))
        {
            p = eq + 1;
            while ((*p != '\0') && (*p != '\n'))
            {
                p++;
            }
            continue;
        }

        UART_ApplyParam(name, value);

        p = end;
        while ((*p != '\0') && (*p != '\n') && (*p != ','))
        {
            p++;
        }
    }
}

static void UART_ApplyParam(const char *name, float value)
{
    if (strcmp(name, "VKP") == 0)
    {
        /* 直立环 Kp 默认是负值（-9.5），限幅必须允许负数 */
        Vertical.Kp = UART_Clamp(value, -1000.0f, 1000.0f);
    }
    else if (strcmp(name, "VKI") == 0)
    {
        Vertical.Ki = UART_Clamp(value, 0.0f, 100.0f);
    }
    else if (strcmp(name, "VKD") == 0)
    {
        Vertical.Kd = UART_Clamp(value, 0.0f, 100.0f);
    }
    else if (strcmp(name, "SKP") == 0)
    {
        /* 允许负值，便于现场调整外环方向 */
        Velocity.Kp = UART_Clamp(value, -1000.0f, 1000.0f);
    }
    else if (strcmp(name, "SKI") == 0)
    {
        /* 允许负值，便于现场调整积分方向 */
        Velocity.Ki = UART_Clamp(value, -1000.0f, 1000.0f);
    }
    else if (strcmp(name, "SKD") == 0)
    {
        Velocity.Kd = UART_Clamp(value, 0.0f, 100.0f);
    }
    else if (strcmp(name, "MID") == 0)
    {
        /* 角度解算范围是 0~360°，中值也必须允许 0~360° */
        MidAngle = UART_Clamp(value, 0.0f, 360.0f);
    }
}

static float UART_Clamp(float v, float lo, float hi)
{
    if (v < lo)
    {
        return lo;
    }
    if (v > hi)
    {
        return hi;
    }
    return v;
}
