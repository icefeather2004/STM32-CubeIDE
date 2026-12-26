#include "IIC.h"


#define OLED12864_Addr	0x78



void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(unsigned char y,unsigned char x,char nChar);
void OLED_ShowCharact16(unsigned char y, unsigned char x, unsigned char *pCharact);

//void OLED_ShowEnglishString(unsigned char y, unsigned char x, unsigned char *pChar);
//void OLED_ShowChineseString(unsigned char u8Line, unsigned char u8Column, unsigned char *pChar);

void OLED_ShowString(unsigned char u8Line, unsigned char u8Column, unsigned char *pChar);

void OLED_ShowNum(unsigned char Line, unsigned char Column, unsigned char Number, unsigned char Length);
void OLED_ShowSignedNum(unsigned char Line, unsigned char Column, char Number, unsigned char Length);
void OLED_ShowHexNum(unsigned char Line, unsigned char Column, unsigned char Number, unsigned char Length);
void OLED_ShowBinNum(unsigned char Line, unsigned char Column, unsigned char Number, unsigned char Length);