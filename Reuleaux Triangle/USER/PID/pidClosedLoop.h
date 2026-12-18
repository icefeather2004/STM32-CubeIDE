/*
 * pidClosedLoop.h
 *
 *  Created on: Oct 17, 2026
 *      Author: ice feather
 */

#ifndef PIDCLOSEDLOOP_H_
#define PIDCLOSEDLOOP_H_

#include "main.h"
#include "pid.h"
#include "..\..\USER\HardWare\Motor.h"
#include "..\..\USER\HardWare\inv_mpu.h"
#include "..\..\USER\HardWare\inv_mpu_dmp_motion_driver.h"
#include "..\..\USER\HardWare\mpu6050.h"
#include "Kalman.h"
#include "math.h"

/*结构体变量声明*/
extern PID_Struct Velocity;//速度环结构体变量
extern PID_Struct Vertical;//直立环结构体变量
extern Kalman_t kalmanZ;   //卡尔曼滤波结构体变量

/*陀螺仪角度及融合角度变量*/
extern short aacx,aacy,aacz;
extern short gyrox,gyroy,gyroz;
extern float pitch;

/*控制标志位*/
extern uint8_t PID_Flag;//PID控制标志位

/*宏定义变量声明*/
extern float VerticalPIDTime;//PID调控周期

/*函数定义声明*/
void VelocityControl();
void VerticalControl();
void KalManFilter_Init();//卡尔曼滤波初始化

float GetAngleZ();
float acc2rotation(float x, float y);

#endif /* PIDCLOSEDLOOP_H_ */
