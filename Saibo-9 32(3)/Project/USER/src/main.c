/*********************************************************************************************************************
 * COPYRIGHT NOTICE
 * Copyright (c) 2020,逐飞科技
 * All rights reserved.
 * 技术讨论QQ群：一群：179029047(已满)  二群：244861897(已满)  三群：824575535
 *
 * 以下所有内容版权均属逐飞科技所有，未经允许不得用于商业用途，
 * 欢迎各位使用并传播本程序，修改内容时必须保留逐飞科技的版权声明。
 *
 * @file       		main
 * @company	   		成都逐飞科技有限公司
 * @author     		逐飞科技(QQ790875685)
 * @version    		查看doc内version文件 版本说明
 * @Software 		MDK FOR C251 V5.60
 * @Target core		STC32G12K128
 * @Taobao   		https://seekfree.taobao.com/
 * @date       		2020-12-18
 ********************************************************************************************************************/

#include "headfile.h"
InrcPidNode slpid;
InrcPidNode srpid;
PosiPidNode mpid;
PosiPidNode epid;
PosiPidNode huan_pid;
 float imu[1];

MainStatusNode MainStatus; //初始化循环状态机
int adflag=0;
float motospeed=25;
unsigned char qidong_flag=1;//1启动


void qidong(void)
{
	if(P14==0)
	{
		for(i = 0;i< 10;i++)
		delay_ms(200);
		qidong_flag=1;
	}
}
/*
 *关于内核频率的设定，可以查看board.h文件
 *在board_init中,已经将P54引脚设置为复位
 *如果需要使用P54引脚,可以在board.c文件中的board_init()函数中删除SET_P54_RESRT即可
 */
void main()
{
    WTST = 0;               //设置程序代码等待参数，赋值为0可将CPU执行程序的速度设置为最快
    
	DisableGlobalIRQ();		//关闭总中断
	
    //sys_clk可选值:35000000，30000000, 27000000. 24000000, 22118400, 20000000, 18432000, 12000000, 11059200, 6000000, 5529600。
    //设置系统频率，此频率需要跟STC-ISP软件中的 <输入用户程序运行的IRC频率>选项的频率一致。
    //如果频率设置不对，将会导致串口的数据不正常,PWM的工作不正常等等。
    sys_clk = 35000000;     //设置系统频率为35MHz
    init_cnt = 1;	      //任务调度开关
//  systerm_int();
	board_init();			//初始化寄存器
	//此处编写用户代码(例如：外设初始化代码等)
//	lcd_init();
//		pit_timer_ms(TIM_4,1);//定时器4初始化
lcd_init();//lcd初始化
	adc_init(ADC_P05,0);						//P03引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P03,0);						//P01引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P02,0);						//P10引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P01,0);	          //P02引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P00,0);						//P00引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P13,0);						//P11引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P15,0);						//P00引脚		具体通道与引脚对应关系可以查看zf_adc.h文件
	adc_init(ADC_P14,0);
//	lcd_showstr(7*8,0,"ADC Init...");
//	GPIOInit(PORTA,13, GPI,0);//PLLInit(PLL180); //初始化
//  DMACount_Init(DMA_CH3,PTA12,65535,DMA_rising_down);
//	ctimer_count_init(TIMN_enum_TIM_0);
	SetPosiPidParm(&epid,2.50,0,10);//设置位置式PID参数——舵机
	SetPosiPidParm(&mpid,4.05,0,20);//三岔舵机转角
	SetPosiPidParm(&huan_pid,3.89,0,10);//十字舵机转角
//	SetPosiPidParm(&wpid,1.2,0,0);//电机差速
//  SetInrcPidParm(&slpid,280,50,370);//设置增量式PID参数——控速左轮
//  SetInrcPidParm(&srpid,280,50,370);//设置增量式PID参数——控速右轮
  SetInrcPidParm(&slpid,215,40,100);//设置增量式PID参数——控速左轮
  SetInrcPidParm(&srpid,215,40,100);//设置增量式PID参数——控速右轮
	slpid.limit_out_abs=50000;
	srpid.limit_out_abs=50000;
  epid.limit_out_abs=150;//舵机PID限幅 400
	mpid.limit_out_abs=150;
//	lcd_showstr(7*8,1,"PID Init...");
	huandaovar.huandao_out_flag=0;
	DoubleMotorPwmInit();//双电机PWM初始化
  ServoPwmInit();//舵机pwm初始化
//	lcd_showstr(7*8,2,"PWM Init...");
	EncoderInit();//编码器初始化
//	lcd_showstr(7*8,3,"CODER Init...");
	SanchaVar.quantity=1;
	SanchaVar.sancha_flag=0;
	MainStatus=zhidao;
	EncoderClear();
	EncoderData.leftLength  = 0;
	EncoderData.rightLength = 0;
	last_lenthL=0;
	CyberData.roadType =SANCHA_IN;
	KeyInit();
	mpu6050_init();
	huandaovar.huandao_flag=1; 
	key_wandao=0;
 
	key_sancha=1;
  pit_timer_ms(TIM_3,1);
	pit_timer_ms(TIM_4,1);//定时器4初始化
	//总中断最后开启
	EnableGlobalIRQ();		//开启总中断
    while(1) 
	{
//		get_mpu6050_accdata();
//  	get_mpu6050_gyro();
//	 mpu_imuUpdate(0.006);
// 		ANOTC_Send2(Exp_V.left,Exp_V.right,Now_V.left,Now_V.right);
//		ANOTC_Send_int16(0xF1,10,data2);
//		ANOTC_Send_int162(0xF2,7,data3);
//    ANOTC_Send(MainStatus,kep_16);		
		ANOTC_Send4(ADC[0],ADC[1],ADC[2],ADC[3],ADC[4],ADC[5],ADC[6],ADC[7]);
		AppDataShowFunction(); //此处编写需要循环执行的代码
	}
}

