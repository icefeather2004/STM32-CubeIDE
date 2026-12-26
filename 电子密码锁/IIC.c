#include "IIC.h"




/***********************************************
IIC总线延时函数
STC15系列单片机DJNZ指令直行时间为4个时钟周期,
晶振为11.0592MHz时约耗时0.36us,执行14次约5us
执行4次约1.44us
普通IIC标准,通信速率不超过100kHz,
***********************************************/
static void IIC_Delay( void )
{
	unsigned char i;
	
	i=13;
	while(--i);
}

/*****************************************************************
初始化IIC端口
*****************************************************************/
void IIC_Init(void)
{
	IIC_SCL = 1;
	IIC_SDA = 1;
}


/*****************************************************************
开始
*****************************************************************/
static void IIC_Start(void)
{
	IIC_SCL = 1;
	IIC_SDA = 1;
  IIC_Delay();
	IIC_SDA = 0;
  IIC_Delay();
	IIC_SCL = 0;
  IIC_Delay();
}


/*****************************************************************
停止
*****************************************************************/
static void IIC_Stop(void)
{
	unsigned char i=250;
	
	IIC_SDA = 0;
	IIC_SCL = 0;
  IIC_Delay();
	IIC_SCL = 1;
  IIC_Delay();
	IIC_SDA = 1;
  IIC_Delay();
	
	//for(;i>0;i--) IIC_Delay();
}


/*****************************************************************
主机产生的应答信号，用于接收从机数据时给从机应答
连续读取的非最末字节后需要输出应答信号
只读取一个字节或连续读取的最后一个字节不需要应答
参数：ack:	ACK产生应答信号;	NACK不产生应答信号
*****************************************************************/
static void IIC_SendAck( IICAckTypedef ack )
{
	IIC_SCL = 0;
	IIC_SDA = ack;
  IIC_Delay();
	IIC_SCL = 1;
  IIC_Delay();
	IIC_SCL = 0;
  IIC_Delay();
	IIC_SDA = 1;		//释放SDA
}


/*****************************************************************
等待从机的应答信号，用于向从机发送数据时确定从机是否在线
理论上每发送一个字节都需要等待应答
但是有些外设应答机制不健全,所以根据情况选择是否需要等待
参数：		ackmode:	ACK 等待应答;	NACK 不等待应答,直接输出一个SCK脉冲
返回值：	1 接收到应答;	0 未接收到
*****************************************************************/
static unsigned char IIC_WaitAck( IICAckTypedef ackmode )
{
	unsigned char ret = 1,ucErrTime = 0;
	
//	IIC_SDA = 1;
//	IIC_Delay();
	IIC_SCL = 1;
	IIC_Delay();
	
	if( ackmode==ACK )
	{
		while(IIC_SDA==1)
		{
			ucErrTime++;
			if(ucErrTime>=250)
			{
				ret = 0;
				break;
			}
		}
	}
	
	IIC_SCL = 0;
	IIC_Delay();
	
	return ret;
}


/*****************************************************************
发送一个字节
参数：		dat:	待发送数据
*****************************************************************/
static void IIC_SendByte( unsigned char dat )
{
	unsigned char i;
	
	for(i=0;i<8;i++)
	{
		IIC_SCL = 0;
		IIC_Delay();
		if(dat&0x80)	IIC_SDA = 1;
		else					IIC_SDA = 0;
		dat <<= 1;
		IIC_Delay();
		IIC_SCL = 1;
		IIC_Delay();
	}
	
	IIC_SCL = 0;
	IIC_Delay();
}


/*****************************************************************
读取一个字节
参数：	ack:	ACK 读取结束后产生应答信号;	NACK 读取结束后不产生应答信号
返回值：读取到的数据
*****************************************************************/
static unsigned char IIC_ReadByte( IICAckTypedef ack )
{
	unsigned char i,recdat = 0;
	
//	IIC_SDA = 1;
//	IIC_Delay();
	
	for(i=0;i<8;i++)
	{
		IIC_SCL = 1;
		IIC_Delay();
		recdat <<= 1;
		if( IIC_SDA==1 )	recdat++;
		IIC_SCL = 0;
		IIC_Delay();
	}
	
	IIC_SendAck( ack );
	
	return	recdat;
}



/*****************************************************************
从IIC设备中读取
参数：	SlaveAddr:	从机设备地址
				cReg：			从机寄存器地址
				*pbuf：			数据存储缓冲区
				cnt：				数据个数
				ackmode：		ACK 等待应答;	NACK 不等待应答,直接输出一个SCK脉冲
返回值：0:正确读取;	1:设备地址错;	2:设备寄存器错;	3:设备读地址错
*****************************************************************/
unsigned char	IIC_Read( unsigned char SlaveAddr, unsigned char cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode )
{
	unsigned char i;
	
	IIC_Start();
	IIC_SendByte(SlaveAddr);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 1;}
	IIC_SendByte(cReg);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 2;}
	
	IIC_Start();
	IIC_SendByte(SlaveAddr+1);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 3;}
	
	for( i=0;i<cnt;i++ )
	{
		if( i==cnt-1 )	pbuf[i] = IIC_ReadByte(NACK);	//最后一个不应答
		else						pbuf[i] = IIC_ReadByte(ACK);	//没接收完，应答
	}
	
	IIC_Stop();
	return 0;
}
/*****************************************************************
从IIC设备中读取, 适用内部寄存器地址为两个字节的IIC设备
参数：	SlaveAddr:	从机设备地址
				cReg：			从机寄存器地址
				*pbuf：			数据存储缓冲区
				cnt：				数据个数
				ackmode：		ACK 等待应答;	NACK 不等待应答,直接输出一个SCK脉冲
返回值：0:正确读取;	1:设备地址错;	2:设备寄存器错;	3:设备读地址错
*****************************************************************/
unsigned char	IIC_Read2( unsigned char SlaveAddr, unsigned int cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode )
{
	unsigned char i;
	
	IIC_Start();
	IIC_SendByte(SlaveAddr);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 1;}
	IIC_SendByte(cReg/256);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 2;}
	IIC_SendByte(cReg%256);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 2;}
	
	IIC_Start();
	IIC_SendByte(SlaveAddr+1);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 3;}
	
	for( i=0;i<cnt;i++ )
	{
		if( i==cnt-1 )	pbuf[i] = IIC_ReadByte(NACK);	//最后一个不应答
		else						pbuf[i] = IIC_ReadByte(ACK);	//没接收完，应答
	}
	
	IIC_Stop();
	return 0;
}

/*****************************************************************
写入到IIC设备
参数：	SlaveAddr:	从机设备地址
				cReg：			从机寄存器
				*pbuf：			数据存储缓冲区
				cnt：				数据个数
				ackmode：		ACK 等待应答;	NACK 不等待应答,直接输出一个SCK脉冲
返回值：0:正确写入;	1:设备地址错;	2:设备寄存器错;
*****************************************************************/
unsigned char IIC_Write( unsigned char SlaveAddr, unsigned char cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode )
{
	unsigned char i;
	
	IIC_Start();
	
	IIC_SendByte(SlaveAddr);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 1;}
	IIC_SendByte(cReg);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 2;}
	
	for( i=0;i<cnt;i++ )
	{
		IIC_SendByte( pbuf[i] );
		IIC_WaitAck(ackmode);
	}
	
	IIC_Stop();
	return 0;
}

//寄存器地址为2字节的IIC器件
unsigned char IIC_Write2( unsigned char SlaveAddr, unsigned int cReg, unsigned char *pbuf, unsigned char cnt, IICAckTypedef ackmode )
{
	unsigned char i;
	
	IIC_Start();
	
	IIC_SendByte(SlaveAddr);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 1;}
	IIC_SendByte(cReg/256);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 2;}
	IIC_SendByte(cReg%256);
	if(	!IIC_WaitAck(ackmode) )	{IIC_Stop();return 2;}
	
	for( i=0;i<cnt;i++ )
	{
		IIC_SendByte( pbuf[i] );
		IIC_WaitAck(ackmode);
	}
	
	IIC_Stop();
	return 0;
}


void IIC_Scan( void )
{
	unsigned char	sAddr;
	
	for( sAddr=0; sAddr<0xFE; sAddr+=2 )
	{		
		IIC_Start();
		
		IIC_SendByte(sAddr);
		
		if(	IIC_WaitAck(ACK) )	{
//			ES = 0;	TI = 1;
//				printf( "\r>>SlaveAddr = 0x%02x is online", sAddr );
//			TI = 0;	ES = 1;
		}
		
		IIC_Stop();
	}
}

