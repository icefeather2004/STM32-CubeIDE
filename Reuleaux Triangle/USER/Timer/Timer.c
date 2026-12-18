/*
 * Timer.c
 *
 *  Created on: Jun 14, 2026
 *      Author: ice feather
 */

#include "Timer.h"

#define OLEDRVTime 100	//OLED现显示刷新周期
#define VelocityPIDTime 40	//速度环调控周期
float VerticalPIDTime = 5;	//直立环调控周期

/*系统嘀嗒定时器回调函数*/
void HAL_SYSTICK_Callback(void)
{
		SysTick_ISR();//为软定时器提供时基
}

//（tim4 1000hz，每1ms进入一次中断）定时器中断回调函数
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		LED_Breath();//呼吸灯
		key();//按键扫描
		Mos_Start();//mos管通断控制
		PID_Switch();//pid调控启停控制
	}
}

void SoftTimer_SetTime()//软定时器设定各任务定时时间
{
	bsp_StartAutoTimer(OLEDDisplay, OLEDRVTime);  // 到 100ms 刷新一次 OLED
	bsp_StartAutoTimer(VerticalPID, VerticalPIDTime);  //直立环调控周期定时
	bsp_StartAutoTimer(VelocityPID, VelocityPIDTime);  //速度环调控周期定时
}

void SoftTimer_Run()//软定时器执行程序，在主循环调用
{
    #define TimeOut 1

	if(Power_Flag == 1 && GyroInit_Flag == 0)//电源开且陀螺仪初始化完成以后才执行控制逻辑
	{
//		if (bsp_CheckTimer(OLEDDisplay) == TimeOut)
//		{
//			OLED_ShowString(0, 0, "Releaux:", OLED_6X8);
//
//			OLED_ShowString(0, 8, "AngleZ:", OLED_6X8);
//			OLED_ShowFloatNum(40, 8, Vertical.Actual, 3, 2, OLED_6X8);//显示实际角度值
//
//			OLED_Update();
//		}

		if(bsp_CheckTimer(VerticalPID) == TimeOut)
		{
			VerticalControl();//内环直立环pd控制器
		}


		if(bsp_CheckTimer(VelocityPID) == TimeOut)
		{
			VelocityControl();//外环速度环pi控制器
		}
	}
}

void LED_Breath()//呼吸灯
{
    static uint8_t pwm_cnt = 0;   // PWM周期计数器
    static int8_t  duty = 0;      // 当前亮度占空比 (0~20)
    static int8_t  dir = 1;       // 方向
    static uint8_t speed_cnt = 0; // 控制呼吸快慢

    if(Power_Flag)
	{
    	pwm_cnt++;
		if (pwm_cnt >= 20)
		{
			pwm_cnt = 0;
		}

		if (pwm_cnt < duty)
		{
			HAL_GPIO_WritePin(WORK_GPIO_Port, WORK_Pin, GPIO_PIN_RESET);
		}
		else
		{
			HAL_GPIO_WritePin(WORK_GPIO_Port, WORK_Pin, GPIO_PIN_SET);
		}

		/*调节占空比，每 50ms 改变一次亮度*/
		speed_cnt++;
		if (speed_cnt >= 50)
		{
			speed_cnt = 0;
			duty += dir;

			if (duty >= 20) dir = -1; // 达到最亮，转为变暗
			if (duty <= 0)  dir = 1;  // 达到最暗，转为变亮
		}
	}
	else
	{
		HAL_GPIO_WritePin(WORK_GPIO_Port, WORK_Pin, GPIO_PIN_SET);
	}


}
