#ifndef __SPI_H
#define __SPI_H
#include "stc15.h"


// SPI
sbit PinSpiMiso = P2 ^ 2;
sbit PinSpiMosi = P2 ^ 3;
sbit PinSpiClk = P2 ^ 4;
sbit PinSpiCs = P2 ^ 5;


void vSpiInit(void) ;

void vSpiWrite1Byte(unsigned char u8Data);
unsigned char u8SpiRead1Byte(void);




#endif
