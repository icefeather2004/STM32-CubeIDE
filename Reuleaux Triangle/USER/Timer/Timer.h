/*
 * Timer.h
 *
 *  Created on: Jun 14, 2026
 *      Author: ice feather
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "main.h"
#include "tim.h"
#include "..\..\USER\HardWare\Motor.h"
#include "..\..\USER\HardWare\key.h"
#include "..\..\USER\ControlLogic\Control.h"
#include "..\..\USER\Timer\FunSoftTimer.h"
#include "..\..\USER\PID\pidClosedLoop.h"

/*宏定义变量声明*/
extern float VerticalPIDTime;

/*外部变量调用声明*/
extern uint8_t EnterSleep_Flag;

/*函数定义声明*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);//定时器回调函数

void PID_Timer();
void LED_Breath();
void GYRO_Timer();//陀螺仪刷新数据定时50ms

void SoftTimer_Run();//软定时器执行程序，在主循环调用
void SoftTimer_SetTime();//软定时器设定各任务定时时间

#endif /* TIMER_H_ */
