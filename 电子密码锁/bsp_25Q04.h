#ifndef __BSP_25Q04_H
#define __BSP_25Q04_H


#include "spi.h"


void vErase25QBlock (unsigned char u8Block) ;

unsigned char u8Read25Q1Byte(unsigned long u32Address);
void vRead25QnByte(unsigned long u32Address,unsigned char n,unsigned char *u8Data);

#endif
