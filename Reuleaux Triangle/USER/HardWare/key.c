/*
 * key.c
 *
 *  Created on: Dec 20, 2025
 *      Author: ice feather
 */
#include "..\..\user\HardWare\key.h"

#define press   1 //按下
#define unpress 0 //未按下

#define time_long  2000//长按时间阈值，按下不放，过多久时间才算长按
#define time_double 200//双击时间阈值，第一次按下松开后隔多久的时间再次按下才算双击
#define time_repeat 100//重复时间阈值，长按之后每隔多久repeat置一次1(控制数字持续增加或减少的速度)


//uint8_t key_flag;/*不同事件标志位,共八位
//                  *（7）空（6）REPEAT（5）LONG（4）DOUBLE（3）SINGLE（2）UP（1）DOWN（0）HOLD
//                  * 不同事件要给key_flag赋不同的值
//                  * 按下按键触发HOLD==1要将最低位置1而不影响其他位，将key_flag |= 0x01//位掩码
//                  * 松开按键触发HOLD==0要将最低位清0而不影响其他位，将key_flag &= ~0x01//位掩码
//                  * "|="  给指定位置1
//                  * "&= ~"给指定位置清0
//                  */

#define key_count  1//接入按键数目4
uint8_t key_flag[key_count];

uint8_t key_getstate(n)//获取本次按键返回值(键码值)函数，只返回当前操作的一个按键的电平,形参n用于指定哪一个按键
{
	if(n==k1)
	{
		if((KEY1_STATE)==0)//按键按下电平被拉低
		{
			return press;//按键按下
		}
	}
//	else if(n==k4)
//	{
//		if((KEY4_STATE)==0)//按键按下电平被拉低
//		{
//			return press;//按键按下
//		}
//	}else if(n==k2)
//	{
//		if((KEY2_STATE)==0)//按键按下电平被拉低
//		{
//			return press;//按键按下
//		}
//	}
//	else if(n==k3)
//	{
//		if((KEY3_STATE)==0)//按键按下电平被拉低
//		{
//			return press;//按键按下
//		}
//	}
	return unpress;//没有按键按下
}

uint8_t flag_check(uint8_t n,uint8_t flag)/*用于主程序检查标志位是1还是0,flag用于指定检查什么标志位,变量flag用位掩码形式传入参数
										   *形参n用于指定检查哪个按键，传入索引号,n为几就读取数组第n个
										   * hold标志位传入0x01，down标志位传入0x02，up标志位传入0x04...
										   */
{
   /*变量&位掩码可检查指定位置是1还是0
	*变量&0x01,最低位为1，结果0x01，最低位为0，结果0x00
	*变量&0x01,次低位为1，结果0x02，次低位为0，结果0x00
	*用if判断，只要不是0x00都判定为真，返回1，否则返回0
	*以此类推
	*/
	if(key_flag[n] & flag)//非0即真
	{
		if(flag != HOLD)//hold标志位自带置1清0，其他标志位读后清零，如果是hold标志位则不需要自动清零标志位
		{
			key_flag[n] &= ~flag;//指定位置清0
		}

		return 1;//指定标志位为1
	}
	return 0;//指定标志位为0
}

void key()//置标志位函数，hold、down、up检测
{
	static uint16_t count,i;//i用于for循环遍历
	static uint16_t time[key_count];
	static uint8_t now[key_count];//本次按键状态
	static uint8_t last[key_count];//上次按键状态
	static uint8_t s[key_count];//状态变量

	for(i=0;i<key_count;i++)//time[i]可依次操作多个按键的time
	{
		if(time[i]>0)
		{
			time[i]--;
		}
	}

	count++;
	if(count>=20)//每隔20ms进入函数一次，消抖
	{
		count=0;

        for(i=0;i<key_count;i++)//for循环依次检查每个按键，走完一个按键的全部流程再走下一个按键的流程
        {
			//每一次last得到的是上一次now的值，而now得到的是本次按键返回的键码值
			last[i]=now[i];//将now的值赋给last，如果程序第一次运行就将0赋给last
			now[i]=key_getstate(i);//将由key_getstate()函数得到的本次键码值赋给now

			if(now[i]==press)//如果按键被按下
			{
				key_flag[i] |= HOLD;//标志位hold=1
			}
			else//如果按键没有被按下
			{
				key_flag[i] &= ~HOLD;//hold=0
			}

			if(now[i]==press && last[i]==unpress)//本次按下，上次未按下，此时刻为按键按下瞬间
			{
				key_flag[i] |= DOWN;//标志位down=1
			}
			if(now[i]==unpress && last[i]==press)//本次松开，上次按下，此时刻按键为松开瞬间
			{
				key_flag[i] |= UP;//标志位up=1
			}

			switch(s[i])//single、double、long、repeat检测
			{
				case 0: //空闲状态,检测按键按下
				if(now[i]==press)//按下，设定长按时间
				{
					time[i]=time_long;//设置长按时间
					s[i]=1;//转入状态1
				}
				break;

				case 1://s=1，按键按下，检测松开，等待长按时间
				if(now[i]==unpress)//按键松开，设定双击时间
				{
					s[i]=2;//转入状态2
					time[i]=time_double;//设置双击时间
				}
				else if(time[i]==0)//长按时间到，设定重复时间，long=1
				{
					s[i]=4;//转入状态4
					time[i]=time_repeat;//重复时间计时
					key_flag[i] |=LONG;//long=1
				}
				break;

				case 2://按键松开，等待按键再次按下，设定双击时间
				if(now[i]==press)//按键在双击时间内按下，double=1
				{
					key_flag[i] |=DOUBLE;//double=1
					s[i]=3;
				}
				else if(time[i]==0)//双击时间到，single=1
				{
					key_flag[i] |=SINGLE;//single=1
					s[i]=0;//转入状态0
				}
				break;

				case 3://按键双击，等待按键松开
				if(now[i]==unpress)//按键松开，返回初始状态0
				{
					s[i]=0;//返回初始状态0
				}
				break;

				case 4://按键已经长按，等待按键松开，等待重复时间
				if(now[i]==unpress)//按键松开
				{
					s[i]=0;//返回初始状态0

				}
				else if(time[i]==0)//按键没松开，重复时间到，repeat=1，按键返回一次状态4，如果一直长按，每100ms返回一次
				{
					time[i]=time_repeat;//重设重复时间

					key_flag[i] |=REPEAT;//repeat=1
					s[i]=4;
				}
				break;

			}
        }

	}
}
