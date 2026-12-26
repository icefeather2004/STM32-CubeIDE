/*
 * sys.c
 *
 *  Created on: Dec 15, 2025
 *      Author: ice feather
 */
#include "sys.h"

void RFID_Systick()//200ms置1标志位 启动RFID寻卡函数
{
	static uint8_t Count;
	Count++;
	if(Count>=200)
	{
		Count=0;
		RFIDCheck_Flag=1;
	}
}

void oled_clear(uint8_t n)//OLED清屏函数
{
	if(OLED_CLEARFLAG==1)
	{
		static uint8_t countup;
	    countup++;
	    if(countup==n)
	    {
		    countup=0;
		    OLED_CLEARFLAG=0;
	    }

	}

}


/* relayflag在密码输入正确后会置1触发继电器开锁函数，
 * 继电器延时5s后会置0relayflag标志位，蜂鸣器的工作
 * 机制是锁开以后鸣叫两声然后关闭，开锁成功以后relay
 * flag标志位为1，第一次进入此函数，laststate的初始值
 * 是0，这两种条件同时满足会触发蜂鸣器函数的第一个if
 * 判断，此时运行标志位run变成1接下来把relayflag(n)
 * 的值赋给laststate，接下来执行第二个if判断，run=1
 * 满足条件，蜂鸣器鸣叫两声后静音，run标志位置0，蜂鸣
 * 器函数在中断回调函数里面每隔1ms调用一次，在5s内也
 * 就是继电器延时还未结束并把relayflag开锁标志位清0时
 * 一定会继续调用蜂鸣器函数多次直至继电器延时结束，此
 * 时由于上一次laststate得到relayflag(n)的赋值变成1，
 * 无法进入第一个if判断，运行标志位未启用，接下来再次
 * 将relayflag的值赋给laststate，由于运行标志位未启用
 * 所以进入不了第二个if判断，蜂鸣器无响应退出函数再次
 * 进入，重复执行直到继电器延时结束，relayflag变成0，
 * 此时再次调用蜂鸣器函数，依然无法进入第一个if判断，
 * 接着将relayflag(n)的值0赋给laststate，重置了last
 * state的状态，为下一次触发作准备
 * */


void buzzer_ring(uint8_t n)//门打开以后，蜂鸣器鸣叫两次后停止,由标志位RELAY_FLAG控制
{
	static uint16_t i;
	static uint16_t count;
	static uint8_t laststate=0;
	static uint8_t flag=1;
	static uint8_t run;//运行标志位

	if(laststate==0 && n==1)
	{
		run=1;//程序运行标志位
	}
	laststate=n;//将relay_flag标志位的值1赋给laststate
	if(run==1)
	{
		count++;

		if(count>=100)//蜂鸣器100ms响一次
		{
			count=0;
			
			BUZZER=flag;//flag标志位控制蜂鸣器引脚电平
			
			flag=!flag;//翻转蜂鸣器引脚电平
			i++;

			if(i>=4)//翻转4次，蜂鸣器响两声
			{
				i=0;
				
				BUZZER=0;//关闭蜂鸣器
				run=0;//运行标志位置0，防止蜂鸣器重复触发
			}
		}
	}
}

void LED_Flash()//LED工作指示灯
{
	static unsigned int count;
	count++;
	if(count>=1000)
	{
		count=0;
		WORK=~WORK;
	}
}
void Timer0_Init(void)		//定时器：1毫秒调用一次
{
	AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式
	TL0 = 0x66;				//设置定时初始值
	TH0 = 0xFC;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	
	//EA=1;
	
	ET0=1;//软件生成的函数没有，需要添加
	EA=1;//软件生成的函数没有，需要添加
	PT0=0;//软件生成的函数没有，需要添加
}

void Timer0_tic() interrupt 1 
{
//		TL0 = 0xCD;				//设置定时初始值
//	  TH0 = 0xD4;				//设置定时初始值
	
//	TL0 = 0x66;				//设置定时初始值
//	TH0 = 0xFC;				//设置定时初始值
	
		relay_control(RELAY_FLAG | SWITCH_FLAG);//在外部使用密码，室内使用按键开门，且只有在外部输入密码时会触发蜂鸣器，内部按键开门蜂鸣器不响
		oled_clear(255);
		buzzer_ring(RELAY_FLAG);
		Key_SysTick();
	  LED_Flash();
		RFID_Systick();
}

void delayms(uint ms)
{
 	uint msi,msj;
	for(msi = 0;msi < ms;msi++)
		for(msj = 0;msj < 112;msj++);
}

void delay4us()
{
	_nop_();
	_nop_();
	_nop_();
	_nop_();
}