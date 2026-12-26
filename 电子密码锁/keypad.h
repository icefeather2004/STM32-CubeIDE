/*
 * keypad.h
 *
 *  Created on: Apr 14, 2026
 *      Author: ice feather
 */

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include "main.h"

sbit H1 = P2^0;
sbit H2 = P2^1;
sbit H3 = P2^2;
sbit H4 = P2^3;

sbit L1 = P2^4;
sbit L2 = P2^5;
sbit L3 = P2^6;

sbit OPENDOOR_SWITCH = P0^2;
sbit OPENDOOR_SW = P5^4;

void Key_SysTick();
uint8_t Key_GetState();
uint8_t Key_GetNum();

#endif /* KEYPAD_H_ */
