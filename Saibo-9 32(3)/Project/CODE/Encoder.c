#include "headfile.h"
#define DIR1 P75
#define DIR2 P76
/*
*  C File Name : uart.c
*  Author : LinXiaozhu
*  File Brief : uart send data function
*  Date : 2019/4/6
*  Copyright ? 2019年 赛博智能车实验室. All rights reserved.
/*变量的定义*/
EncoderDataNode EncoderData;
const static float speed_Para =  GEAR_PROPOR / LINE_OF_CODER /  POOR_SPEED;

/*函数的定义*/
//编码器初始化
void EncoderInit(void)
{
  ctimer_count_init(CTIM1_P35);//左
	ctimer_count_init(CTIM0_P34);
}

//编码器积分数据清空
void EncoderClear(void)
{
	ctimer_count_clean(CTIM1_P35);
	ctimer_count_clean(CTIM0_P34);
}

//编码器数据读取
void EncoderDataGet(void)
{
  //左编码器
	if(DIR1 == 1)
		{
			EncoderData.leftEncoder = ctimer_count_read(CTIM0_P34);
		}
		else
		{
			EncoderData.leftEncoder= ctimer_count_read(CTIM0_P34) * -1;
		}

  //右编码器
			if(DIR2 == 0)
		{
			EncoderData.rightEncoder = ctimer_count_read(CTIM1_P35);
		}
		else
		{
			EncoderData.rightEncoder = ctimer_count_read(CTIM1_P35) * -1;
		}
		
		//清零
		EncoderClear();
		
		
		EncoderData.leftLength  += EncoderData.leftEncoder  * speed_Para;
		EncoderData.rightLength += EncoderData.rightEncoder * speed_Para;
}

//encoder
//int vset_left=0;
//int vset_right=0;
int leftcnt,rightcnt;

//int leftverr,rightverr;
//int deltleftv,deltrightv;
//
//void v_control(void)
//{  
//  EncoderDataGet();
//  
//  leftcnt=EncoderData.leftEncoder;
//  rightcnt=EncoderData.rightEncoder;
//  
//  leftverr=leftcnt*1-vset_left;
//  rightverr=rightcnt*1-vset_right;
//  
//  deltleftv=CalcPosiPidOut(&v_leftPid,0,leftverr);
//  deltrightv=CalcPosiPidOut(&v_rightPid,0,rightverr);
//  
//  PwmInfo.MotorPwm.duty_motor1=1000-deltrightv;
//  PwmInfo.MotorPwm.duty_motor2=1000-deltleftv; 
//}
