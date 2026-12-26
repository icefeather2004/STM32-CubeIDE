/*
 * keypad.c
 *
 *  Created on: Apr 14, 2026
 *      Author: ice feather
 */

#include "keypad.h"

unsigned char Key_Num;

uint8_t Key_GetNum()
{
	uint8_t Temp;
	if(Key_Num)
	{
		Temp=Key_Num;
		Key_Num=0;
		return Temp;
	}
	return 0;
}


uint8_t Key_GetState()//按键逐列扫描
{
	//第一列数字
  L1=0;
	L2=1;
	L3=1;
	
	if(H1==0) return 1;
	if(H2==0) return 4;
	if(H3==0) return 7;
	if(H4==0) return 11;//确认

	L1=1;
	L2=1;
	L3=1;
	//第二列数字
	L1=1;
	L2=0;
	L3=1;

	if(H1==0) return 2;
	if(H2==0) return 5;
	if(H3==0) return 8;
	if(H4==0) return 10;//0

	L1=1;
	L2=1;
	L3=1;
	//第三列数字
	L1=1;
	L2=1;
	L3=0;

	if(H1==0) return 3;
	if(H2==0) return 6;
	if(H3==0) return 9;
	if(H4==0) return 12;//取消

	L1=1;
	L2=1;
	L3=1;

	//开门按键
	if(OPENDOOR_SWITCH==0) return 13;
	if(OPENDOOR_SW==0) return 14;

	return 0;
}

void Key_SysTick()//按键模块调用定时器
{
	static uint8_t count;
	static uint8_t Current_State;//本次状态
	static uint8_t Previous_State;//上次状态

	count++;

	if(count>=20)//20ms进一次判断
	{
		count=0;

		Previous_State = Current_State;//把本次状态的值赋给上次状态
		Current_State = Key_GetState();

		if(Current_State == 0 && Previous_State != 0)//检测到按键按下以后松手的瞬间
		{
			Key_Num = Previous_State;
		}
	}
}
