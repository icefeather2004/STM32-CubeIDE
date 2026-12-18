/*
 * Motor.h
 *
 *  Created on: Oct 9, 2026
 *      Author: ice feather
 */

#ifndef MOTOR_H_
#define MOTOR_H_

#include "main.h"
#include "tim.h"
#include "math.h"
#include <stdlib.h>
#include "..\..\USER\PID\pid.h"

/*DIR控制方向，高电平正转，BRAKE控制启停，高电平启动，低电平刹车*/
#define DIR(x)   x?  HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_SET):\
		             HAL_GPIO_WritePin(DIR_GPIO_Port, DIR_Pin, GPIO_PIN_RESET)
#define BRAKE(x) x?  HAL_GPIO_WritePin(BRAKE_GPIO_Port, BRAKE_Pin, GPIO_PIN_SET):\
		             HAL_GPIO_WritePin(BRAKE_GPIO_Port, BRAKE_Pin, GPIO_PIN_RESET)
#define EN(x)    x?  HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_SET):\
		             HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET)

void BLDCMotor_SetSpeed(int16_t DutyCycle);
void BLDCMotor_SpeedControl();

float MotorEncoder_GetSpeed();

extern PID_Struct Speed_ClosedLoop;
extern volatile int32_t MotorSpeed_Target;


#endif /* MOTOR_H_ */
