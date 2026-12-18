/*
 * Control.h
 *
 *  Created on: Nov 6, 2026
 *      Author: ice feather
 */

#ifndef CONTROLLOGIC_CONTROL_H_
#define CONTROLLOGIC_CONTROL_H_

#include "main.h"
#include "..\..\USER\HardWare\Key.h"
#include "tim.h"
#include "..\..\USER\HardWare\inv_mpu.h"
#include "..\..\USER\HardWare\inv_mpu_dmp_motion_driver.h"
#include "..\..\USER\HardWare\mpu6050.h"
#include "..\..\USER\HardWare\OLED.h"
#include "..\..\USER\PID\pidClosedLoop.h"
#include "..\..\USER\Timer\FunSoftTimer.h"

#define Mos(x) x? HAL_GPIO_WritePin(MOS_GPIO_Port,MOS_Pin,GPIO_PIN_SET):\
                  HAL_GPIO_WritePin(MOS_GPIO_Port,MOS_Pin,GPIO_PIN_RESET)

/*声明外部变量*/
extern Kalman_t kalmanZ;      // 卡尔曼滤波结构体变量

/*控制标志位*/
extern uint8_t MPUInit_Flag;//陀螺仪初始化标志位
extern uint8_t Power_Flag;//mos管状态标志位
extern uint8_t GyroInit_Flag;
extern uint8_t PID_Flag;
extern uint8_t EnterSleep_Flag;

/*函数定义声明*/
void Mos_Start();
void PID_Switch();
void Gyroscope_Init();//陀螺仪等外设初始化控制
void PowerMode_Management();//电源状态管理（在while循环调用）
void Enter_StopMode();//长按关闭电源后，单片机进入深度休眠模式

void SystemClock_Config(void);

#endif /* CONTROLLOGIC_CONTROL_H_ */
