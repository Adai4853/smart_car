#ifndef __MOTORSERVO_H_
#define __MOTORSERVO_H_
#include "common.h"
//电机PWM结构体
typedef struct
{
    int duty_max;
    int duty_min;
    int32 duty_motor1;    //电机PWM占空比
    int32 duty_motor2;
    int duty_motor3;
    int duty_motor4;
}MotorPwmNode;

//舵机PWM结构体
typedef struct
{
    int servo_delta_duty;
    int servo_duty_mid;
    int servo_duty_min;
    int servo_duty_max;
}ServoPwmNode;



void DoubleMotorPwmInit(void);//电机初始化
void SetMotorPwmDuty(void);

void ServoPwmInit(void);//舵机初始化
void SetServoPwmDuty(void);//设置舵机占空比

void v_control(void);

extern MotorPwmNode MotorPwm;
extern ServoPwmNode ServoPwm;
#endif