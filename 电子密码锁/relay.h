/*
 * relay.h
 *
 *  Created on: Apr 14, 2026
 *      Author: ice feather
 */

#ifndef RELAY_H_
#define RELAY_H_

#include "main.h"

sbit RELAY = P0^1;//继电器电平控制引脚

void relay_control(uint8_t n);
void relay_countdown(uint8_t n);

extern uint8_t RELAY_FLAG;
extern uint8_t SWITCH_FLAG;

#endif /* RELAY_H_ */
