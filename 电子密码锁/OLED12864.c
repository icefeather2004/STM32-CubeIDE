#include <STC15F2K60S2.H>
#include "OLED12864.h"
#include "FONT.h"
#include "bsp_25Q04.h"

// 汉字字模缓存
static unsigned char data u8FontBuffer[32] = {0};


/*------------------------------------------------
                    写入命令
------------------------------------------------*/
void OLED_WriteCommand(unsigned char Cmd)
{
	IIC_Write( OLED12864_Addr , 0x00, &Cmd, 1, NACK );
}


/*------------------------------------------------
                    写入数据
------------------------------------------------*/
void OLED_WriteData(unsigned char Dat)
{
	IIC_Write( OLED12864_Addr , 0x40, &Dat, 1, NACK );
}



/**
  * @brief  OLED设置光标位置
  * @param  Y 以左上角为原点，向下方向的坐标，范围：0~7
  * @param  X 以左上角为原点，向右方向的坐标，范围：0~127
  * @retval 无
  */
void OLED_SetCursor(unsigned char Y, unsigned char X)
{
	OLED_WriteCommand(0xB0 | Y);									//设置Y位置
	OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));	//设置X位置高4位
	OLED_WriteCommand(0x00 | (X & 0x0F));					//设置X位置低4位
}

/**
  * @brief  OLED清屏
  * @param  无
  * @retval 无
  */
void OLED_Clear(void)
{  
	unsigned char i, j;
	for (j = 0; j < 8; j++)
	{
		OLED_SetCursor(j, 0);
		for(i = 0; i < 128; i++)
		{
			OLED_WriteData(0x00);
		}
	}
}

//显示8*16字符
//x:列（0~127）		y:行（0~7）	nChar:字符
void OLED_ShowChar(unsigned char y,unsigned char x,char nChar)
{
	unsigned char i;
	
	//显示上半部分内容
	OLED_SetCursor( y, x );	
	for (i = 0; i < 8; i++)	OLED_WriteData( asc2_1608[nChar-0x20][i][0]);
	
	//显示下半部分内容
	OLED_SetCursor( y+1, x );	
	for (i = 0; i < 8; i++)	OLED_WriteData( asc2_1608[nChar-0x20][i][1]);	
}

//显示13*32字符
//x:列（0~127）		y:行（0~7）	nChar:字符('0'~'9')
void OLED_ShowChar32(unsigned char y,unsigned char x,char nChar)
{
	unsigned char i;
	
	OLED_SetCursor( y, x );	
	for (i = 0; i < 16; i++)	OLED_WriteData( asc2_3216[nChar-'0'][i][0]);
	
	OLED_SetCursor( y+1, x );	
	for (i = 0; i < 16; i++)	OLED_WriteData( asc2_3216[nChar-'0'][i][1]);
	
	OLED_SetCursor( y+2, x );	
	for (i = 0; i < 16; i++)	OLED_WriteData( asc2_3216[nChar-'0'][i][2]);
	
	OLED_SetCursor( y+3, x );	
	for (i = 0; i < 16; i++)	OLED_WriteData( asc2_3216[nChar-'0'][i][3]);
}

///**
//  * @brief  OLED显示字符串
//  * @param  y 起始行位置，范围：0~7
//  * @param  x 起始列位置，范围：0~127
//  * @param  String 要显示的字符串，范围：ASCII可见字符
//  * @retval 无
//  */
// 
////OLED显示英文字符串
//void OLED_ShowEnglishString(unsigned char y, unsigned char x, unsigned char *pChar)
//{

//	while (*pChar) 	
//	{	
//		OLED_ShowChar( y, x, *pChar);
//		
//		pChar ++;
//		if( x<120 )	
//		{	
//			x += 8 ;
//		}
//		else
//		{
//			if( y<5 )
//			{
//				y += 2;
//				x = 0;
//			}
//			else break;
//		}
//	}
//}




/**
  * @brief  从字库中查找出字模,存入全局变量 u8FontBuffer
  * @param  pCharact 要显示的一个字符
  * @retval 无
  */
static void Get_HzMat(unsigned char *pCharact )
{		    
	unsigned char data	q,w;
	unsigned long data 	Flash_Offset;
	
	q = pCharact[0] - 0xA1;
	w = pCharact[1] - 0xA1;
	Flash_Offset = ( 94 * q + w );
	Flash_Offset *= 32;	//得到字库中的字节偏移量

	vRead25QnByte( Flash_Offset, 32, u8FontBuffer );	
}

/**
  * @brief  OLED显示一个汉字
  * @param  y 行位置，范围：0~7
  * @param  x 列位置，范围：0~127
  * @param  pCharact 要显示的一个字符，范围：汉字字符 从汉字库中获取
  * @retval 无
  */
void OLED_ShowCharact16(unsigned char y, unsigned char x, unsigned char *pCharact)
{
	unsigned char i;
	
	Get_HzMat( pCharact );	
	
	//显示上半部分内容
	OLED_SetCursor( y, x );	
	for (i = 0; i < 16; i++)	OLED_WriteData( u8FontBuffer[i]);
	
	//显示下半部分内容
	OLED_SetCursor( y+1, x );	
	for (i = 0; i < 16; i++)	OLED_WriteData( u8FontBuffer[i+16]);
}


////OLED显示中文字符串
//void OLED_ShowChineseString(unsigned char y, unsigned char x, unsigned char *pStr)
//{
// 	
//	while (*pStr) 	
//	{
//	  OLED_ShowCharact16( y, x, pStr);	
//		pStr += 2;
//		
//		if( x<112 )	
//		{
//			x += 16 ;
//		}
//		else
//		{
//			if( y<5 )
//			{
//				y += 2;
//				x = 0;
//			}
//			else break;
//		}
//	}
//}


//OLED显示中英文字符串
void OLED_ShowString(unsigned char y, unsigned char x, unsigned char *pStr)
{
 
	while (*pStr) 	
	{
		//英文字符
		if(*pStr < 128)
		{
		  OLED_ShowChar( y, x, *pStr);
			pStr ++;
			if( x<120 )	
			{	
				x += 8 ;
			}
			else
			{
				if( y<5 )
				{
					y += 2;
					x = 0;
				}
				else break;
			}
		}
		//中文字符
		else			
		{
			OLED_ShowCharact16( y, x, pStr);	
			pStr += 2;
			
			if( x<112 )	
			{
				x += 16 ;
			}
			else
			{
				if( y<5 )
				{
					y += 2;
					x = 0;
				}
				else break;
			}
		}
	}	
}



/**
  * @brief  OLED初始化
  * @param  无
  * @retval 无
  */
void OLED_Init(void)
{
	 
	unsigned char i ;
	
	for (i = 0; i < 10; i++)			//上电延时
	{
		 
	}
	
	
	OLED_WriteCommand(0xAE);	//关闭显示
	
	OLED_WriteCommand(0xD5);	//设置显示时钟分频比/振荡器频率
	OLED_WriteCommand(0x80);
	
	OLED_WriteCommand(0xA8);	//设置多路复用率
	OLED_WriteCommand(0x3F);
	
	OLED_WriteCommand(0xD3);	//设置显示偏移
	OLED_WriteCommand(0x00);
	
	OLED_WriteCommand(0x40);	//设置显示开始行
	
	OLED_WriteCommand(0xA1);	//设置左右方向，0xA1正常 0xA0左右反置
	OLED_WriteCommand(0xC8);	//设置上下方向，0xC8正常 0xC0上下反置


	
	OLED_WriteCommand(0xDA);	//设置COM引脚硬件配置
	OLED_WriteCommand(0x12);
	
	OLED_WriteCommand(0x81);	//设置对比度控制
	OLED_WriteCommand(0xCF);

	OLED_WriteCommand(0xD9);	//设置预充电周期
	OLED_WriteCommand(0xF1);

	OLED_WriteCommand(0xDB);	//设置VCOMH取消选择级别
	OLED_WriteCommand(0x30);


//	OLED_WriteCommand(0x20);	//设置 行地址+1 
//	OLED_WriteCommand(0x00);	//设置 行地址+1 

	OLED_WriteCommand(0xA4);	//设置整个显示打开/关闭

	OLED_WriteCommand(0xA6);	//设置正常/倒转显示

	OLED_Clear();				//OLED清屏
	
	OLED_WriteCommand(0x8D);	//设置充电泵
	OLED_WriteCommand(0x14);

	OLED_WriteCommand(0xAF);	//开启显示
	
}










#if 0 
/**
  * @brief  OLED次方函数
  * @retval 返回值等于X的Y次方
  */


unsigned char OLED_Pow(unsigned char X, unsigned char Y)
{
	unsigned char Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}


/**
  * @brief  OLED显示数字（十进制，正数）
  * @param  Line 起始行位置，范围：1~4
  * @param  Column 起始列位置，范围：1~16
  * @param  Number 要显示的数字，范围：0~4294967295
  * @param  Length 要显示数字的长度，范围：1~10
  * @retval 无
  */

 
void OLED_ShowNum(unsigned char Line, unsigned char Column, unsigned char Number, unsigned char Length)
{
	unsigned char i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}
 

/**
  * @brief  OLED显示数字（十进制，带符号数）
  * @param  Line 起始行位置，范围：1~4
  * @param  Column 起始列位置，范围：1~16
  * @param  Number 要显示的数字，范围：-2147483648~2147483647
  * @param  Length 要显示数字的长度，范围：1~10
  * @retval 无
  */

 
void OLED_ShowSignedNum(unsigned char Line, unsigned char Column, char Number, unsigned char Length)
{
	unsigned char i;
	unsigned char Number1;
	if (Number >= 0)
	{
		OLED_ShowChar(Line, Column, '+');
		Number1 = Number;
	}
	else
	{
		OLED_ShowChar(Line, Column, '-');
		Number1 = -Number;
	}
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i + 1, Number1 / OLED_Pow(10, Length - i - 1) % 10 + '0');
	}
}
 


/**
  * @brief  OLED显示数字（十六进制，正数）
  * @param  Line 起始行位置，范围：1~4
  * @param  Column 起始列位置，范围：1~16
  * @param  Number 要显示的数字，范围：0~0xFFFFFFFF
  * @param  Length 要显示数字的长度，范围：1~8
  * @retval 无
  */

 
void OLED_ShowHexNum(unsigned char Line, unsigned char Column, unsigned char Number, unsigned char Length)
{
	unsigned char i, SingleNumber;
	for (i = 0; i < Length; i++)							
	{
		SingleNumber = Number / OLED_Pow(16, Length - i - 1) % 16;
		if (SingleNumber < 10)
		{
			OLED_ShowChar(Line, Column + i, SingleNumber + '0');
		}
		else
		{
			OLED_ShowChar(Line, Column + i, SingleNumber - 10 + 'A');
		}
	}
}
 


/**
  * @brief  OLED显示数字（二进制，正数）
  * @param  Line 起始行位置，范围：1~4
  * @param  Column 起始列位置，范围：1~16
  * @param  Number 要显示的数字，范围：0~1111 1111 1111 1111
  * @param  Length 要显示数字的长度，范围：1~16
  * @retval 无
  */

 
void OLED_ShowBinNum(unsigned char Line, unsigned char Column, unsigned char Number, unsigned char Length)
{
	unsigned char i;
	for (i = 0; i < Length; i++)							
	{
		OLED_ShowChar(Line, Column + i, Number / OLED_Pow(2, Length - i - 1) % 2 + '0');
	}
}

#endif
