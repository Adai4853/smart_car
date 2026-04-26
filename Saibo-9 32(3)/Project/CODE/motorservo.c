#include "motorservo.h"
#include "headfile.h"
#define DIR3 P45
#define DIR4 P46
MotorPwmNode MotorPwm = {8000, 0, 3500 ,3500 ,1000 ,1000};
//ServoPwmNode ServoPwm = {0, 1220,614, 1844};
ServoPwmNode ServoPwm = {0, 790,640, 940};
//ServoPwmNode ServoPwm = {0, 1520,750, 2250};

void DoubleMotorPwmInit(void)
{
	pwm_init(PWMA_CH3P_P24,11250, 3000);//左电机
//	pwm_set_gpio(PWMA_CH1P_P60);
	gpio_mode(P4_5,GPO_PP);
	DIR3=1;//1正转
	pwm_init(PWMA_CH1P_P10,11250, 3000);//右电机
	gpio_mode(P4_6,GPO_PP);
	DIR4=1;
}
void SetMotorPwmDuty(void)
{
	//方向控制
		 if(MotorPwm.duty_motor1>0) 
	 {
		 DIR3=1;
	 }//左
	else 
	{
	   DIR3=0;
		MotorPwm.duty_motor1=-MotorPwm.duty_motor1;
	}
	
	if(MotorPwm.duty_motor2>0)
	{
	   DIR4=1;
	}
  else
	{
		 DIR4=0;
		MotorPwm.duty_motor2=-MotorPwm.duty_motor2;
	}
	
    //限制范围
	  
	if(MotorPwm.duty_motor1 > MotorPwm.duty_max)
    {
        MotorPwm.duty_motor1 = MotorPwm.duty_max;
    }
    else if(MotorPwm.duty_motor1 < MotorPwm.duty_min)
    {
        MotorPwm.duty_motor1 = MotorPwm.duty_min;
    }
		
    if(MotorPwm.duty_motor2 > MotorPwm.duty_max)
    {
        MotorPwm.duty_motor2 = MotorPwm.duty_max;
    }
    else if(MotorPwm.duty_motor2 < MotorPwm.duty_min)
    {
        MotorPwm.duty_motor2 = MotorPwm.duty_min;
    }

	pwm_duty(PWMA_CH3P_P24,MotorPwm.duty_motor1);//左电机
	pwm_duty(PWMA_CH1P_P10,MotorPwm.duty_motor2);//右电机
		if(DIR3==0)
		{
	MotorPwm.duty_motor1=-MotorPwm.duty_motor1;
		}
if(DIR4==0)
{
	MotorPwm.duty_motor2=-MotorPwm.duty_motor2;
}
}

void ServoPwmInit(void)
{
	pwm_init(PWMB_CH3_P33,80, ServoPwm.servo_duty_mid);
	
}
void SetServoPwmDuty(void)
{
    int duty = 0;
    duty = ServoPwm.servo_delta_duty + ServoPwm.servo_duty_mid;
    //占空比范围限制
    if(duty > ServoPwm.servo_duty_max)
    {
        duty = ServoPwm.servo_duty_max;
    }
    else if(duty < ServoPwm.servo_duty_min)
    {
        duty = ServoPwm.servo_duty_min;
    }
		pwm_duty(PWMB_CH3_P33,  duty);
}