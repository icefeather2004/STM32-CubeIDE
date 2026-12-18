/*
 * pidClosedLoop.c
 *
 *  Created on: Oct 17, 2026
 *      Author: ice feather
 */
#include "pidClosedLoop.h"

short gyrox,gyroy,gyroz;
short aacx,aacy,aacz;

float MidAngle = 270.5f;//机械中值

//卡尔曼融合滤波和角度解算部分变量

#define gyroZ_OFF -0.8f

Kalman_t kalmanZ;      // 卡尔曼滤波结构体
float gyroZ;           // 换算后的Z轴角速度

/*
 * 陀螺仪沿x、y、z三个轴相旋转的角速度，这里在空间直角坐标系z轴垂直地面，但是在陀螺仪
 * 从水平放置改成竖直放置以后z轴相对地面水平，而这个方向所对应的正是莱洛三角形竖向放
 * 置沿轴心旋转的方向，因此取z轴角速度作为莱洛三角形的实际角速度
 */
float kalAngleZ;       // 卡尔曼滤波后的Z轴角度
float pitch;

//将陀螺仪加速度转换为角度
float acc2rotation(float x, float y)
{
	if (y == 0) y = 0.001f; // 防止除0
	if (y < 0){
		return atanf(x / y) / 1.570796f * 90.0f + 180.0f;
	}
	else if (x < 0){
		return (atanf(x / y) / 1.570796f * 90.0f + 360.0f);
	}
	else{
		return (atanf(x / y) / 1.570796f * 90.0f);
	}
}

float GetAngleZ()//将陀螺仪所获取角速度和原始角度解算为莱洛三角z轴方向角度值
{
	pitch = acc2rotation((float)aacx, (float)aacy);

	// MPU_Init() 设置量程是 ±2000dps，灵敏度是 16.4
	gyroZ = (float)gyroz / 16.4f + gyroZ_OFF;

	// 内环固定 10ms 调用一次，dt 直接等于 0.01 秒
	kalAngleZ = Kalman_GetAngle(&kalmanZ, pitch, gyroZ, VerticalPIDTime/1000.0f);
	return kalAngleZ;
}

void KalManFilter_Init()//卡尔曼滤波初始化
{
	MPU_Get_Accelerometer(&aacx, &aacy, &aacz);//获取原始角度值
	pitch = acc2rotation((float)aacx, (float)aacy);//解算角度

	Kalman_Init(&kalmanZ);
	Kalman_SetAngle(&kalmanZ, pitch);
}

/*莱洛三角串级pid程序，由内环直立环（角度环）以及外环速度环组成*/


/*内外环结构体变量*/

PID_Struct Velocity = {//速度环
		.Kp = -0.20,
		.Ki = 0 ,
		.Kd = -0.02,

		.CumMax = 10,
		.OutMax = 20.0f,
};

PID_Struct Vertical = {//角度环
		.Kp = -17.5,//负
		.Ki = 0,
		.Kd = 0.80,//正

		.CumMax = 0,
		.OutMax = 100,
};

/*内外环PID控制器*/

void VelocityControl()//外环速度环pi控制器
{
	Velocity.ErrorCurr = MotorEncoder_GetSpeed();//获取编码器计数值
	PIDCalculate1(&Velocity);//传入结构体变量地址
}

void VerticalControl()//内环直立环pd控制器
{

		MPU_Get_Gyroscope(&gyrox, &gyroy, &gyroz);//获取角速度
		MPU_Get_Accelerometer(&aacx, &aacy, &aacz);//获取原始角度值
		Vertical.Actual = GetAngleZ();//实际值为陀螺仪测量角速度和原始角度解算出实际角度值

		if(PID_Flag)
		{

			Vertical.Target = MidAngle + Velocity.Out;//目标值为平衡时的角度中值+速度环输出

			Vertical.Err = gyroZ;//角速度作为微分项的误差

			PIDCalculate2(&Vertical);//传入结构体变量地址

			BLDCMotor_SetSpeed(Vertical.Out);//pid输出作为占空比控制电机转速
		}else
		{
			BLDCMotor_SetSpeed(0);
		}

}
