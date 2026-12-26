#include "bsp_25q04.h"
 
 

#if 0
void vSet25QWriteEN(void)
{
 
  PinSpiCs = 0 ; 
	vSpiWrite1Byte(0x06);
	PinSpiCs = 1 ; 
}



void vErase25QBlock (unsigned char u8Block)
{
   vSet25QWriteEN();
 
  PinSpiCs = 0 ; 
	vSpiWrite1Byte(0x52); 
	vSpiWrite1Byte(0x00);
	vSpiWrite1Byte(0x00);
	vSpiWrite1Byte(u8Block);
 	
	PinSpiCs = 1;
}




unsigned char u8Read25Q1Byte(unsigned long u32Address)
{
	unsigned char u8Data ;
  PinSpiCs = 0 ;  
	
	
	vSpiWrite1Byte(0x03);
	vSpiWrite1Byte((u32Address >>16) & 0x0000ff);
	vSpiWrite1Byte((u32Address >>8) & 0x0000ff);
	vSpiWrite1Byte((u32Address  ) & 0x0000ff);
	
	u8Data = u8SpiRead1Byte(); 
	PinSpiCs = 1 ;
	
return u8Data ;


}

#endif



void vRead25QnByte(unsigned long u32Address,unsigned char n,unsigned char *u8Data)
{
	unsigned char i;
  PinSpiCs = 0 ; 	
	vSpiWrite1Byte(0x03);
	vSpiWrite1Byte((u32Address >>16) & 0x0000ff);
	vSpiWrite1Byte((u32Address >>8) & 0x0000ff);
	vSpiWrite1Byte((u32Address  ) & 0x0000ff);
	for(i = 0 ;i < n ;i++)	
	  u8Data[i] = u8SpiRead1Byte();
	PinSpiCs = 1 ;
}




