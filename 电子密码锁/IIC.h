#ifndef _BSP_IIC_H_
#define	_BSP_IIC_H_

#include <STC15F2K60S2.H>

/***** IIC引脚定义 *****/
sbit	IIC_SDA = P4^2;
sbit	IIC_SCL = P4^1;


///***** IIC延时时间,单位us *****/
//#define	I2C_TIME  				4

/***** IIC应答定义 *****/
typedef	enum{
	ACK,			//应答
	NACK,			//不应答
}IICAckTypedef;

void					IIC_Init(void);
unsigned char	IIC_Read( unsigned char SlaveAddr, unsigned char cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode );
unsigned char	IIC_Write( unsigned char SlaveAddr, unsigned char cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode );
unsigned char	IIC_Read2( unsigned char SlaveAddr, unsigned int cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode );
unsigned char	IIC_Write2( unsigned char SlaveAddr, unsigned int cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode );

void		IIC_Scan( void );

#endif
