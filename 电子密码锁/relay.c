/*
 * relay.c
 *
 *  Created on: Apr 14, 2026
 *      Author: ice feather
 */

#include "relay.h"

void relay_control(unsigned char n)//继电器控制
{
	static uint32_t relay_count=0;
	if(n!=0)
	{
		RELAY=1;//继电器开
		relay_count++;
		if(relay_count>=5000)//五秒钟时间到
		{
			relay_count=0;
			RELAY=0;//继电器关
			RELAY_FLAG=0;//触发标志位置0
			SWITCH_FLAG=0;//触发标志位置0
		}
	}
	else
	{
		RELAY=0;//继电器关
		relay_count=0;//计数清零

	}

}


