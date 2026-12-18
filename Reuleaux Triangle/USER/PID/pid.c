/*
 * pid.c
 *
 *  Created on: Jun 8, 2026
 *      Author: ice feather
 */

#include "pid.h"
#include "math.h"


void PIDCalculate1(PID_Struct *PID)//速度环pid运算
{
	//误差积分及积分限幅
	if(PID -> Ki != 0.0f)
	{
		if(fabs(PID->ErrorCurr) < PID->CumMax)
		{
			PID->ErrorInt += PID->ErrorCurr;
		}
		if (PID->ErrorInt > PID->CumMax)   PID->ErrorInt = PID->CumMax;
		if (PID->ErrorInt < -PID->CumMax)  PID->ErrorInt = -PID->CumMax;
	}
	else
	{
		PID->ErrorInt = 0.0f;
	}

	//pid计算
	PID->Out = PID->Kp * PID->ErrorCurr + PID->Ki * PID->ErrorInt + PID->Kd * (PID->ErrorCurr - PID->ErrorPre);

	//获取上次误差
	PID->ErrorPre = PID->ErrorCurr;

	//输出限幅
	if(PID->Out > PID->OutMax) {PID->Out = PID->OutMax;}
	if(PID->Out < -PID->OutMax) {PID->Out = -PID->OutMax;}

}


void PIDCalculate2(PID_Struct *PID)//角度环pid运算
{


    //获取当前和上次误差
	PID->ErrorPre = PID->ErrorCurr;
	PID->ErrorCurr = PID->Target-PID->Actual;

	//积分限幅
	if(PID -> Ki != 0.0f)
	{
		if(fabs(PID->ErrorCurr) < PID->CumMax)
		{
			PID->ErrorInt += PID->ErrorCurr;
		}
		if (PID->ErrorInt > PID->CumMax)   PID->ErrorInt = PID->CumMax;
		if (PID->ErrorInt < -PID->CumMax)  PID->ErrorInt = -PID->CumMax;
	}
	else
	{
		PID->ErrorInt = 0.0f;
	}

	//PID计算
	PID->Out = PID->Kp * PID->ErrorCurr + PID->Ki * PID->ErrorInt +PID->Kd * PID->Err;//这里的Err是角度环专用来存储角速度的变量


	//输出限幅
	if(PID->Out > PID->OutMax) {PID->Out = PID->OutMax;}
	if(PID->Out < -PID->OutMax) {PID->Out = -PID->OutMax;}
}
