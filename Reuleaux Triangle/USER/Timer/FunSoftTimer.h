#include "stm32g4xx_hal.h"

#ifndef __FUNSOFTTIME_H
#define __FUNSOFTTIME_H

/*
	�ڴ˶������ɸ������ʱ��ȫ�ֱ���
	ע�⣬��������__IO �� volatile����Ϊ����������жϺ���������ͬʱ�����ʣ��п�����ɱ����������Ż���
*/


#define OLEDDisplay           (0)//OLED数据刷新显示
#define VelocityPID           (1)//速度环PID调控
#define VerticalPID           (2)//直立环PID调控
#define WakeUPTimer           (3)//单片机唤醒后判定按键动作定时
#define SpeedUPTimer		  (4)//缓加速定时
#define SpeedDownTimer        (5)


#define TMR_COUNT	           (6)		/* �����ʱ���ĸ��� ����ʱ��ID��Χ 0 - 3) */

/* ��ʱ���ṹ�壬��Ա���������� volatile, ����C�������Ż�ʱ���������� */
typedef enum
{
    TMR_ONCE_MODE = 0,		/* һ�ι���ģʽ */
    TMR_AUTO_MODE = 1		/* �Զ���ʱ����ģʽ */
} TMR_MODE_E;

/* ��ʱ���ṹ�壬��Ա���������� volatile, ����C�������Ż�ʱ���������� */
typedef struct
{
    volatile uint8_t Mode;		/* ������ģʽ��1���� */
    volatile uint8_t Flag;		/* ��ʱ�����־  */
    volatile uint32_t Count;	/* ������ */
    volatile uint32_t PreLoad;	/* ������Ԥװֵ */
} SOFT_TMR;

/* �ṩ������C�ļ����õĺ��� */

void bsp_InitTimer(void);
void SysTick_ISR(void) ;
 
void bsp_StartOnceTimer(uint8_t _id, uint32_t _period);
void bsp_StartAutoTimer(uint8_t _id, uint32_t _period);
void bsp_StopTimer(uint8_t _id);
uint8_t bsp_CheckTimer(uint8_t _id);
int32_t bsp_GetRunTime(void);
int32_t bsp_CheckRunTime(int32_t _LastTime);

 

#endif
