#ifndef _ACKERMAN_H_
#define _ACKERMAN_H_

#include "common.h"
#include "My_Math.h"
#include "headfile.h"
typedef struct _ACKERMAN
{
	double Ackm_k;    //差速二次项系数
	float Ackm_differ;//差速一次项系数
	float Ackm_width; //车身宽度
	float Ackm_length;//车身长度
	float Ackm_var;     //速度差原值
	int limit_rate; //限幅百分比
}ACKERMAN;
extern ACKERMAN AckmVar;//阿克曼差速信息

//阿克曼差速
extern void Ackm_init(const float car_width,const float car_length,const double ackm_k,const float ackm_di);
extern void AckmDifSpeed(const int servoout, const float sumerr, const int exspeed, float *ex_speed_l, float *ex_speed_r);
extern float GetServoAngle(int servo_lsd);
extern int GetServoOut(float angle);
extern void ReverseAckman(int ex_speed_l, int ex_speed_r, int *servoout, float sumerr);


#endif