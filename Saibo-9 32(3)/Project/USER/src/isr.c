///*********************************************************************************************************************
// * COPYRIGHT NOTICE
// * Copyright (c) 2020,逐飞科技
// * All rights reserved.
// * 技术讨论QQ群：一群：179029047(已满)  二群：244861897(已满)  三群：824575535
// *
// * 以下所有内容版权均属逐飞科技所有，未经允许不得用于商业用途，
// * 欢迎各位使用并传播本程序，修改内容时必须保留逐飞科技的版权声明。
// *
// * @file       		isr
// * @company	   		成都逐飞科技有限公司
// * @author     		逐飞科技(QQ790875685)
// * @version    		查看doc内version文件 版本说明
// * @Software 			MDK FOR C251 V5.60
// * @Target core		STC32G12K128
// * @Taobao   			https://seekfree.taobao.com/
// * @date       		2020-4-14
// ********************************************************************************************************************/
#include "headfile.h"

SpeedNode Now_V;
SpeedNode Exp_V;

extern InrcPidNode slpid;
extern InrcPidNode srpid;
extern PosiPidNode mpid;
extern PosiPidNode epid;
extern struct DataShowFunctionNode DataShowFunction;
void v_control(void)
{
  float ad_l,ad_r;
	EncoderDataGet();
	 Now_V.left =EncoderData.leftEncoder;//从编码器读到的实时速度——左轮
  Now_V.right=EncoderData.rightEncoder;//右轮
    Exp_V.left  = speed_L;
    Exp_V.right = speed_R;
  ad_l=CalcInrcPidOut(&slpid, Exp_V.left, Now_V.left);//计算左轮增量式输出
  ad_r=CalcInrcPidOut(&srpid, Exp_V.right, Now_V.right);//右轮
    
	MotorPwm.duty_motor1 += ad_l;//左轮
  MotorPwm.duty_motor2 += ad_r;//右轮
//  MotorPwm.duty_motor1 =1000 ;//左轮
//  MotorPwm.duty_motor2 =1000;//右轮
}
void v1_control(void)
{
  float ad_l,ad_r;
	EncoderDataGet();
  Now_V.left =EncoderData.leftEncoder;//从编码器读到的实时速度——左轮
  Now_V.right=EncoderData.rightEncoder;//右轮
    Exp_V.left  = motospeed;
    Exp_V.right = motospeed;
  ad_l=CalcInrcPidOut(&slpid, Exp_V.left, Now_V.left);//计算左轮增量式输出
  ad_r=CalcInrcPidOut(&srpid, Exp_V.right, Now_V.right);//右轮
//
  MotorPwm.duty_motor1 += ad_l;//左轮
  MotorPwm.duty_motor2 += ad_r;//右轮
}
//UART1中断
void UART1_Isr() interrupt 4
{
    uint8 res;
	static uint8 dwon_count;
    if(UART1_GET_TX_FLAG)
    {
        UART1_CLEAR_TX_FLAG;
        busy[1] = 0;
    }
    if(UART1_GET_RX_FLAG)
    {
        UART1_CLEAR_RX_FLAG;
        res = SBUF;
        //程序自动下载
        if(res == 0x7F)
        {
            if(dwon_count++ > 20)
                IAP_CONTR = 0x60;
        }
        else
        {
            dwon_count = 0;
        }
    }
}

//UART2中断
void UART2_Isr() interrupt 8
{
    if(UART2_GET_TX_FLAG)
	{
        UART2_CLEAR_TX_FLAG;
		busy[2] = 0;
	}
    if(UART2_GET_RX_FLAG)
	{
        UART2_CLEAR_RX_FLAG;
		//接收数据寄存器为：S2BUF

	}
}


//UART3中断
void UART3_Isr() interrupt 17
{
    if(UART3_GET_TX_FLAG)
	{
        UART3_CLEAR_TX_FLAG;
		busy[3] = 0;
	}
    if(UART3_GET_RX_FLAG)
	{
        UART3_CLEAR_RX_FLAG;
		//接收数据寄存器为：S3BUF

	}
}


//UART4中断
void UART4_Isr() interrupt 18
{
    if(UART4_GET_TX_FLAG)
	{
        UART4_CLEAR_TX_FLAG;
		busy[4] = 0;
	}
    if(UART4_GET_RX_FLAG)
	{
        UART4_CLEAR_RX_FLAG;

		//接收数据寄存器为：S4BUF;
		if(wireless_type == WIRELESS_SI24R1)
        {
            wireless_uart_callback();           //无线转串口回调函数
        }
        else if(wireless_type == WIRELESS_CH9141)
        {
            bluetooth_ch9141_uart_callback();   //蓝牙转串口回调函数
        }
	}
}


void INT0_Isr() interrupt 0
{
	
}
void INT1_Isr() interrupt 2
{

}
void INT2_Isr() interrupt 10
{
	INT2_CLEAR_FLAG;  //清除中断标志
}
void INT3_Isr() interrupt 11
{
	INT3_CLEAR_FLAG;  //清除中断标志
}

void INT4_Isr() interrupt 16
{
	INT4_CLEAR_FLAG;  //清除中断标志
}

void TM0_Isr() interrupt 1
{

}

void TM1_Isr() interrupt 3
{

}
void TM2_Isr() interrupt 12
{
	TIM2_CLEAR_FLAG;  //清除中断标志
	
}
void TM3_Isr() interrupt 19
{
	
	Beep_End();
	if(init_cnt == 1)  //任务调度开关
	{
		Loop_Check();
		if(SwitchMessage.SwitchValue==SWITCH_NULL || SwitchMessage.SwitchValue==SWITCH2_ON)
		{
		duty_Loop();
		}			//启动任务调度
//    else if(SwitchMessage.SwitchValue==SWITCH1_ON)
//   {
	 //duty1_Loop();
//	 }
 }
	TIM3_CLEAR_FLAG; //清除中断标志
}
	
void TM4_Isr() interrupt 20
{
//	get_mpu6050_accdata();
//	get_mpu6050_gyro();
//	mpu_imuUpdate(0.006);
	mpu6050_get_gyro();
		TIM4_CLEAR_FLAG; //清除中断标志
}
