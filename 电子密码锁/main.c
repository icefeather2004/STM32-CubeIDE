#include "OLED12864.h"
#include "keypad.h"
#include "relay.h"
#include "sys.h"
#include "main.h"
#include <stdio.h>
#include "rc522.h"

//变量定义
uint8_t KeyNum;//接返回的键码值

uint16_t PassWord;//存储密码

uint8_t count;//输入密码位数计次

uint8_t RELAY_FLAG=0;//继电器动作控制标志位

uint16_t OLED_CLEARFLAG=0;//oled清屏控制标志位

uint8_t SWITCH_FLAG=0;//继电器动作控制标志位（室内开门按键）

uint8_t RFIDCheck_Flag=0;//RFID寻卡控制标志位

static uint8_t OLED_AlreadyClear=0;//oled已经清屏标志位，防止清屏函数重复触发

char OledStringBuf[16]; //OLED缓冲区

//各端口初始化配置
void GpioPort_Init()
{
	P0M1 &= ~0x03; //P00~P01推挽输出
	P0M0 |= 0x03;

	P4M1 &= ~0x20; //P45推挽输出
	P4M0 |= 0x20;

	P2M0 &= ~0x0f; //P20~23准双向口上拉
	P2M1 &= ~0x0f; 

	P2M0 &= ~0x70; //P24~26准双向口
	P2M1 &= ~0x70; 

	//P4M0 |= 0x06; //SCL,SDA推挽输出
	//P4M1 &= ~0x06; 	
	
	P4M0 &= ~0x06; 
	P4M1 &= ~0x06; //SCL,SDA准双向口

}

void Delay1000ms(void)	//@11.0592MHz
{
	unsigned char data i, j, k;
	
	i = 43;
	j = 6;
	k = 203;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

//oled开机画面显示
void OLED_ShowLogo()
{
	//OLED_ShowString(3, 0,"DesignedBy YIHAN" ); 
	OLED_ShowString(3, 20,"123 Studio" );  
	Delay1000ms();
	OLED_Clear();
}

void Update_Password_Display()
{
	uint8_t i;
	for(i = 0; i < 4; i++)
	{
		if(i < count) 
		{
			OledStringBuf[i] = '*'; 
		}
		else 
		{
			OledStringBuf[i] = ' '; 
		}
	}
	OledStringBuf[4] = '\0';	
	OLED_ShowString(2, 90, OledStringBuf);
}

void RFID_Check()//RFID检测卡号
{
	uint8_t CardNum;
	if(RFIDCheck_Flag==1)
	{
		RFIDCheck_Flag=0;
		
		CardNum=Rc522Test();
		if(CardNum==0)
		{
			OLED_ShowString(6, 0,"Invalid Card!" );
			OLED_CLEARFLAG=1;
			OLED_AlreadyClear=0;
		}
		else if(CardNum==1 || CardNum==2 || CardNum==3)
		{
			OLED_ShowString(6, 0,"Access Granted" );
			OLED_CLEARFLAG=1;
			OLED_AlreadyClear=0;
			RELAY_FLAG=1;//开锁
		}		
	}
}

void OLED_ClearAftergow()//密码输入/刷卡 正确/错误后显示的correct/error！会在显示一段时间后清除
{
		if(OLED_CLEARFLAG==0 && OLED_AlreadyClear==0)
		{
			OLED_ShowString(4, 0,"       " );
			OLED_ShowString(6, 0,"               " );
			OLED_AlreadyClear=1;
		}
}

void main()
{
	  
		GpioPort_Init();
		BUZZER = 0;
		RELAY = 0;
	
		OLED_Init();
	  RFID_Init();//rfid初始化
	  Timer0_Init();  //开启定时器0
	
		OLED_ShowLogo();
		
		OLED_ShowString(0, 0,"Electronic Lock" );  
		OLED_ShowString(2, 0,"password:" );

		Update_Password_Display();
		
    while(1)
    {
			RFID_Check();

			KeyNum=Key_GetNum();

			if(KeyNum)
			{
				if(KeyNum<=10)//输入的密码区间设置在1-10之间
				{
								if(count<4)//限制输入密码位数为四位
								{
									 PassWord *= 10;//进位
									 PassWord += KeyNum%10;//1~9%10=1~9,10%10=0,获取1位密码，按下按键10返回0
										count++;//输入密码位数计次
								}

							Update_Password_Display();	
				}
				if(KeyNum==11)//确认
				{
					if(PassWord==1231)//密码正确,密码是1231
					{
						OLED_ShowString(4, 0,"CORRECT" );
						OLED_CLEARFLAG=1;
						OLED_AlreadyClear=0;

						RELAY_FLAG=1;//开锁
						PassWord=0;
						count=0;
						Update_Password_Display();
						
					}else//密码错误
					{
						OLED_ShowString(4, 0,"ERROR!" );
						OLED_CLEARFLAG=1;
						OLED_AlreadyClear=0;

						RELAY_FLAG=0;//无响应
						PassWord=0;
						count=0;
						Update_Password_Display();
					}
				}
				if(KeyNum==12)//取消
				{
					PassWord=0;
					count=0;
					Update_Password_Display();
				}
				if(KeyNum==13 || KeyNum==14)//室内一键开门
				{
					SWITCH_FLAG=1;
				}
			}
			
			OLED_ClearAftergow();//oled消影
			
		}
        
        
}