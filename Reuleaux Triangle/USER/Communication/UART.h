/*
 * UART.h
 *
 * VOFA+ 通信模块（自包含）
 *
 * 设计约束：
 *   - 所有代码只在 USER/Communication 目录内；
 *   - 不修改 main.c / Timer.c / PID 等外部文件；
 *   - 模块通过 TIM6 构造函数自启动，删除整个 Communication 文件夹后，
 *     TIM6、串口回调和协议解析一起消失，不影响其他代码。
 *
 * VOFA+ 协议：JustFloat
 *   帧格式：N 个 float（小端） + 00 00 80 7F
 *
 * 上行通道（10 路）：
 *   CH1  Vertical.Target
 *   CH2  Vertical.Actual（即 Roll）
 *   CH3  gyroz
 *   CH4  Vertical.Out（PWM）
 *   CH5  Velocity.ErrorCurr（编码器速度）
 *   CH6  Velocity.Out
 *   CH7  Vertical.Kp
 *   CH8  Vertical.Kd
 *   CH9  Velocity.Kp
 *   CH10 Velocity.Ki
 *
 * 下行命令（文本，一条命令以换行/逗号分隔）：
 *   VKP=1.2   直立环 Kp
 *   VKI=0.0   直立环 Ki
 *   VKD=0.1   直立环 Kd
 *   SKP=0.5   速度环 Kp
 *   SKI=0.0   速度环 Ki
 *   SKD=0.0   速度环 Kd
 *   MID=-90   机械平衡点
 *
 * 发送频率：50Hz（TIM6 1kHz / 20）
 * 串口参数：USART2，115200，8N1
 */

#ifndef COMMUNICATION_UART_H_
#define COMMUNICATION_UART_H_

#include "main.h"

#define UART_TELEMETRY_CHANNELS  10U

#endif /* COMMUNICATION_UART_H_ */
