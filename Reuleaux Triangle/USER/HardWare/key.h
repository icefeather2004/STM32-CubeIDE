/*
 * key.h
 *
 *  Created on: Dec 20, 2025
 *      Author: ice feather
 */

#ifndef KEY_H_
#define KEY_H_

#include "main.h"

#define KEY1_STATE HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin)//宏定义按键gpio
//#define KEY2_STATE HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin)
//#define KEY3_STATE HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin)
//#define	KEY4_STATE HAL_GPIO_ReadPin(KEY4_GPIO_Port, KEY4_Pin)


/*每个标志位位掩码宏定义*/
#define HOLD    0x01
#define DOWN    0x02
#define UP      0x04
#define SINGLE  0x08
#define DOUBLE  0x10
#define LONG    0x20
#define REPEAT  0x40

/*索引号*/
#define k1 0
#define k4 1
#define k2 2
#define k3 3

uint8_t key_getstate();
void key();
uint8_t flag_check(uint8_t n,uint8_t flag);

#endif /* KEY_H_ */
