/*
 * sys.h
 *
 *  Created on: Dec 15, 2025
 *      Author: ice feather
 */

#ifndef SYS_H_
#define SYS_H_

#include "main.h"
#include <intrins.h>

extern uint8_t RELAY_FLAG;
extern uint16_t OLED_CLEARFLAG;
extern uint8_t SWITCH_FLAG;
extern uint8_t RFIDCheck_Flag;

sbit BUZZER = P0^0; 		
sbit WORK = P4^5;

void Timer0_Init(void);
void relay_control(uint8_t n);
void oled_clear(uint8_t n);
void buzzer_ring(uint8_t n);
void Key_SysTick();
void delayms(uint ms);
void delay4us();

#endif /* SYS_H_ */
