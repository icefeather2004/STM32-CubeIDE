/*
 * Motor.c
 *
 *  Created on: Oct 9, 2026
 *      Author: ice feather
 */

#include "Motor.h"
/*电机驱动代码，对编码无刷电机进行速度闭环控制*/

float Encoder_lowout=0;
float Encoder_lowout_last=0;
float a=0.2f;

//电机驱动函数,占空比输入范围-100%~100%
void BLDCMotor_SetSpeed(int16_t DutyCycle)
{
	#define Motor_DeadBand 10//电机死区

	int16_t Duty;
	int16_t DutyM;

	uint8_t Dir_Typ = 0;
	uint8_t EN_Typ = 0;
	uint8_t Brake_Typ = 0;

	Dir_Typ = (DutyCycle>0)? 1:0;//判断输入占空比的正负，用于对方向控制引脚进行使能控制
	EN_Typ = (DutyCycle==0)? 0:1;//判断输入占空比是否为0值，用于对使能引脚的使能控制
	Brake_Typ = (DutyCycle != 0)? 0:1;//判断输入占空比是否非0，用于对电子刹车引脚进行使能控制

	if(DutyCycle>100) DutyCycle = 100;
	if(DutyCycle<-100) DutyCycle = -100;

	Duty = abs(DutyCycle);//对输入值取绝对值，防止传入负数

	if(Duty == 0)
	{
		DutyM = 0;
	}else{
		DutyM = Motor_DeadBand + Duty * (100-Motor_DeadBand)/100;
	}

	DIR(Dir_Typ);//方向使能引脚
	EN(EN_Typ);//启停使能引脚
	BRAKE(Brake_Typ);//电子刹车使能引脚

	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,DutyM);//设置pwm占空比
}

float MotorEncoder_GetSpeed()//电机编码器返回电机转动速度值，需要获取编码器返回值时调用此函数
{
	int16_t Speed;

	Speed = (int16_t)__HAL_TIM_GET_COUNTER(&htim4);//获取计数值
	__HAL_TIM_SET_COUNTER(&htim4, 0);//计数值清零

	Encoder_lowout = (1-a)*Speed+a*Encoder_lowout_last;
	Encoder_lowout_last = Encoder_lowout;

	return Encoder_lowout;//返回计数值
}

/*对电机进行闭环控制*/

//速度环控制
PID_Struct Speed_ClosedLoop = {
		.Kp = 1,
		.Ki = 0.8,
		.Kd = 0,
		.CumMax = 80,
		.OutMax = 100,
};

void BLDCMotor_SpeedControl()//速度环pid运算
{
	Speed_ClosedLoop.Target = 0;

	int16_t Speed = MotorEncoder_GetSpeed();

	Speed_ClosedLoop.Actual = Speed;

	PIDCalculate2(&Speed_ClosedLoop);

	BLDCMotor_SetSpeed((int16_t)Speed_ClosedLoop.Out);
}



