#include "spi.h"
#include "STC15.H"
#include "intrins.h"

void vSpiInit(void)
 {
	PinSpiClk = 0 ; 
	//时钟极性为0 默认低电平
	PinSpiMosi = 1 ;
	PinSpiMiso = 1 ;
	PinSpiCs  = 1 ;
  //芯片一般低电平使能 所以这是不选择芯片
 }
	 
	 
void vSpiWrite1Byte(unsigned char u8Data)
{
  unsigned char i;	
	for(i = 0 ;i < 8 ; i++)
	{
		 PinSpiClk = 0 ;
  	 PinSpiMosi = ( u8Data & 0x80);
  	 PinSpiClk = 1 ;
		 u8Data <<= 1 ;
	} 
	PinSpiClk = 0 ;
}


unsigned char u8SpiRead1Byte(void)
{
  unsigned char i,u8Data;
	u8Data = 0 ; 
	
	for(i = 0 ; i< 8 ; i++)
	{
    u8Data <<= 1 ;
		PinSpiClk = 0; 
		u8Data |=  PinSpiMiso ;	
    PinSpiClk = 1;    	
 	} 
	PinSpiClk = 0; 
	return u8Data;
}




