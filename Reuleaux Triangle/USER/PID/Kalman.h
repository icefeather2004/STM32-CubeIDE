/*
 * Kalman.h
 *
 *  Created on: Nov 14, 2026
 *      Author: ice feather
 */

/* Copyright (C) 2012 Kristian Lauszus, TKJ Electronics. All rights reserved.

 This software may be distributed and modified under the terms of the GNU
 General Public License version 2 (GPL2) as published by the Free Software
 Foundation and appearing in the file GPL2.TXT included in the packaging of
 this file. Please note that GPL2 Section 2[b] requires that all works based
 on this software must also be made publicly available under the terms of
 the GPL2 ("Copyleft").

 Contact information
 -------------------

 Kristian Lauszus, TKJ Electronics
 Web      :  http://www.tkjelectronics.com
 e-mail   :  kristianl@tkjelectronics.com
 */

#ifndef PID_KALMAN_H_
#define PID_KALMAN_H_

#include <stdint.h>
#include "main.h"

typedef struct {
    float Q_angle;   // 加速度计过程噪声方差
    float Q_bias;    // 陀螺仪零偏过程噪声方差
    float R_measure; // 测量噪声方差
    float angle;     // 卡尔曼滤波计算出的最优角度
    float bias;      // 计算出的陀螺仪零偏
    float rate;      // 去除零偏后的净角速度
    float P[2][2];   // 2x2 误差协方差矩阵
} Kalman_t;

// 1. 初始化卡尔曼结构体（对应原 C++ 构造函数 Kalman()）
static inline void Kalman_Init(Kalman_t *klm) {
    klm->Q_angle   = 0.001f;
    klm->Q_bias    = 0.003f;
    klm->R_measure = 0.03f;

    klm->angle = 0.0f;
    klm->bias  = 0.0f;
    klm->rate  = 0.0f;

    klm->P[0][0] = 0.0f;
    klm->P[0][1] = 0.0f;
    klm->P[1][0] = 0.0f;
    klm->P[1][1] = 0.0f;
}

// 2. 设置初始角度（对应原 kalmanZ.setAngle(pitch)）
static inline void Kalman_SetAngle(Kalman_t *klm, float newAngle) {
    klm->angle = newAngle;
}

// 3. 卡尔曼滤波核心计算（对应原 kalmanZ.getAngle(newAngle, newRate, dt)）
static inline float Kalman_GetAngle(Kalman_t *klm, float newAngle, float newRate, float dt) {
    /* Step 1: 预测状态 */
    klm->rate = newRate - klm->bias;
    klm->angle += dt * klm->rate;

    /* Step 2: 预测误差协方差矩阵 */
    klm->P[0][0] += dt * (dt * klm->P[1][1] - klm->P[0][1] - klm->P[1][0] + klm->Q_angle);
    klm->P[0][1] -= dt * klm->P[1][1];
    klm->P[1][0] -= dt * klm->P[1][1];
    klm->P[1][1] += klm->Q_bias * dt;

    /* Step 4 & 5: 计算卡尔曼增益 K */
    float S = klm->P[0][0] + klm->R_measure;
    float K[2];
    K[0] = klm->P[0][0] / S;
    K[1] = klm->P[1][0] / S;

    /* Step 3 & 6: 利用测量残差更新最优角度与零偏 */
    float y = newAngle - klm->angle;
    klm->angle += K[0] * y;
    klm->bias  += K[1] * y;

    /* Step 7: 更新误差协方差矩阵（已修复原版 P[0][0] 提前被覆盖的 Bug） */
    float P00_temp = klm->P[0][0];
    float P01_temp = klm->P[0][1];

    klm->P[0][0] -= K[0] * P00_temp;
    klm->P[0][1] -= K[0] * P01_temp;
    klm->P[1][0] -= K[1] * P00_temp;
    klm->P[1][1] -= K[1] * P01_temp;

    return klm->angle;
}

#endif /* PID_KALMAN_H_ */
