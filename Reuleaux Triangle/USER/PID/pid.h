/*
 * pid.h
 *
 *  Created on: Jun 8, 2026
 *      Author: ice feather
 */

#ifndef PID_H_
#define PID_H_

#include "main.h"

typedef struct//结构体变量
{
	float Target;
	float Actual;
	float Out;

	float Err;

	float Kp;
	float Ki;
	float Kd;

	float Error;
	float ErrorPre;
	float ErrorCurr;

	float ErrorInt;
	float CumMax;
	float OutMax;

	float OutPre;//上次输出
	float OutAct;//实际输出

	float PreActual;

}PID_Struct;

void PIDCalculate1(PID_Struct *PID);
void PIDCalculate2(PID_Struct *PID);

extern uint8_t state;

#endif /* PID_H_ */
