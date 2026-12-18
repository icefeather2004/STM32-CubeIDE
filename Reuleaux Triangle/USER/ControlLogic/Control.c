/*
 * Control.c
 *
 *  Created on: Nov 6, 2026
 *      Author: ice feather
 */

#include "Control.h"

//控制标志位
uint8_t Power_Flag = 0;//mos管状态标志位
uint8_t PowerAlreadyON_Flag = 0;//单次执行互锁标志位
uint8_t GyroInit_Flag = 0;//陀螺仪初始化标志位
uint8_t PID_Flag = 0;//PID控制标志位
uint8_t EnterSleep_Flag = 0;//休眠模式标志位
uint8_t ShowLogo_Flag = 0;//显示标志位

//宏定义
#define ON 1
#define OFF 0

void Gyroscope_Init()//陀螺仪等外设初始化控制
{
  if(GyroInit_Flag)
  {
	  HAL_Delay(200);//等MOS/BOOST后的5V稳定
	  MPU_Init();//mpu6050初始化
	  KalManFilter_Init();//卡尔曼滤波初始化
	  OLED_Init();//OLED初始化
	  GyroInit_Flag = 0;//单次执行控制
  }
}

void PID_Switch()//短按开启和关闭pid
{
	if(flag_check(k1,SINGLE) && Power_Flag == 1)
	{
		PID_Flag = !PID_Flag;
	}
}

void Mos_Start()//按键控制mos管通断,在定时器调用
{
	if(flag_check(k1,LONG))
	{
		Power_Flag = !Power_Flag;//翻转电源控制标志位
	}
}

void PowerMode_Management()//电源状态管理（在while循环调用）
{
	if(Power_Flag == 1 && PowerAlreadyON_Flag == 0)//电源开
	{
		PowerAlreadyON_Flag = 1;//互锁标志位
		EnterSleep_Flag = 0;
		Mos(ON);//电源开
		GyroInit_Flag = 1;//初始化陀螺仪等外设
		OLED_DisplayOn();//打开显示屏
		ShowLogo_Flag = 1;
		HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);//开启pwm
	}
	else if(Power_Flag == 0 && PowerAlreadyON_Flag == 1)//电源关
	{
		PowerAlreadyON_Flag = 0;//互锁标志位
		PID_Flag = 0;//关闭PID调控
		Mos(OFF);//电源关
		OLED_DisplayOff();//关闭显示屏
		HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_4);//关闭pwm
		bsp_StartOnceTimer(WakeUPTimer, 2000);//软定时器设定2s的单次定时器
	}

	Enter_StopMode();//mos管关断后单片机进入深度休眠模式

}

void Enter_StopMode()//长按关闭电源后，单片机进入深度休眠模式
{
	if(Power_Flag == 0)
	{
		if(bsp_CheckTimer(WakeUPTimer) == 1)//查询定时时间
		{
			EnterSleep_Flag = 1;
		}
		if(EnterSleep_Flag == 1 && HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_SET)//长按关机以后2s倒计时结束，确定没有按键按下
		{
			EnterSleep_Flag = 0;//清零标志位

			HAL_SuspendTick();
			HAL_TIM_Base_Stop_IT(&htim2);

			// 1. 清除休眠前可能残留的按键中断标志，并打开 EXTI4 唤醒通道
			__HAL_GPIO_EXTI_CLEAR_IT(KEY1_Pin);
			HAL_NVIC_EnableIRQ(EXTI4_IRQn);

			HAL_PWREx_EnterSTOP1Mode(PWR_STOPENTRY_WFI);//进入休眠模式

			//按键按下外部中断触发唤醒后从此处继续执行

			SystemClock_Config();//恢复170MHz主频
			HAL_ResumeTick();//恢复SysTick时基

			HAL_NVIC_DisableIRQ(EXTI4_IRQn);//关闭外部中断
			HAL_TIM_Base_Start_IT(&htim2);//开启TIM2

			bsp_StartOnceTimer(WakeUPTimer, 2000);//重新装载 2s 单次软定时器
		}
	}
}

//void OLEDShowLogo()
//{
//	if(Power_Flag == 1 && ShowLogo_Flag == 1)//开机
//	{
//		OLED_ShowString(14 , 8 , "Designed" , OLED_6X8);
//		OLED_ShowString(14 , 16, "By yihan", OLED_6X8);
//		OLED_Update();
//		OLEDTimer_Flag = 1;//倒计时5s
//		if(OLEDTimer_Flag == 0)//时间到
//		{
//			OLED_Clear();//
//
//		}
//	}
//}

//void Jumping_StateMachine()//状态机控制三角形起跳，直立和关闭三种状态（放在while循环调用）
//{
//	static int16_t Speed = 50;
//	static int8_t Direction;
//	uint8_t Timer_Init = 0;
//
//	switch(State)
//	{
//	case 0://检测角度
//		if(fabs(MidAngle - Vertical.Actual) < 15.0f)//已经位于平衡区域
//		{
//			State = 3;//直接进入PID调控
//		}
//		else if(Vertical.Actual > MidAngle + 15.0f)//在中值左侧起跳
//		{
//			Speed = 0;//初始化速度
//			Direction = 1;//动量轮正转
//			State = 1;//切入模式1
//		}
//		else//在中值右侧起跳
//		{
//			Speed = 0;//初始化速度
//			Direction = -1;//动量轮反转
//			state = 1;//切入模式1
//		}
//		break;
//
//		case 1://阶段1：飞轮加速到最大速度蓄能
//
//			if(!Timer_Init)
//			{
//				bsp_StartAutoTimer(SpeedUPTimer, 20);//设定20ms定时
//				Timer_init = 1;
//			}
//
//			if(bsp_CheckTimer(SpeedUPTimer) == 1)
//			{
//				Speed++;
//				BLDCMotor_SetSpeed(Direction * Speed);
//				if(Speed % 100 == 0)
//				{
//					Timer_Init = 0;//重置标志位
//					BLDCMotor_SetSpeed(0);//停止动量轮
//					State = 2;//切换至状态2
//				}
//			}
//
//			break;
//		case 2://阶段2：反向将动量轮加速到最大，进行起跳
//
//			if(!Timer_Init)
//			{
//				bsp_StartOnceTimer(SpeedDownTimer, 40);//设定40ms定时
//				Timer_init = 1;
//			}
//
//			if(bsp_CheckTimer(SpeedDownTimer) == 1)
//			{
//				Timer_init = 0;
//				BLDCMotor_SetSpeed(Direction * -60);//反向加速
//			}
//
//			if(fabs(MidAngle - CurrentAngle) < 30.0f)
//			{
//				State = 3;//进入状态3进行串级pid调控
//			}
//			else if(fabs(MidAngle - CurrentAngle) > 30.0f)//
//			{
//				Speed = 0;//初始化速度
//				State = 0;//切入模式0
//			}
//
//				break;
//		case 3:
//			if(fabs(MidAngle - CurrentAngle) > 30.0f)//
//			{
//				PID_Flag = 0;//关闭PID
//				BLDCMotor_SetSpeed(0);//刹车
//				State = 0;//切入模式0
//			}else
//			{
//				PID_Flag = 1;//开启PID
//			}
//				break;
//		default:
//				break;
//	}
//}
