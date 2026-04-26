#include "headfile.h"
unsigned char init_cnt = 0; //任务调度开关
LoopTypedef Loop;
extern InrcPidNode slpid;
extern InrcPidNode srpid;
extern PosiPidNode mpid;
extern PosiPidNode epid;
extern _HUANDAOVAR_ huandaovar;
#define LED P52
#define  tube_1 P71
#define  tube_2 P73
int chujie=0;//出界标志位
//int huandao=0;//环岛标志为，0为未进，1为已近
float a=0;
int moto=20;
float y_angle=0;
float speed_L=0;
float speed_R=0;
int g;
int chujie_false=0;
int zhijiaowan=0;
extern int AD_G_Left,AD_G_LeftM,AD_G_Middle,AD_G_RightM,AD_G_Right;
extern MainStatusNode MainStatus;
extern unsigned char qidong_flag;
int32 time_clk=0;//每隔五毫秒计数一次

void Loop_Check(void)
{
	Loop.cnt_2ms ++;
	Loop.cnt_5ms ++;
	Loop.cnt_10ms ++;
	Loop.cnt_20ms ++;
	Loop.cnt_50ms ++;
	Loop.check_flag = 1;
}
/*******************duty_loop mode1*******************/
void duty_Loop(void)
{
	if(Loop.check_flag == 1)
	{
		duty_1ms();  //1ms
		
		if(Loop.cnt_2ms >=2)   //2ms
		{
			duty_2ms();
			Loop.cnt_2ms = 0;
		}
		if(Loop.cnt_5ms >=5)   //5ms
		{
			duty_5ms();
			Loop.cnt_5ms = 0;
		}
		if(Loop.cnt_10ms >=10) //10ms
		{
			duty_10ms();
			Loop.cnt_10ms = 0;
		}
		if(Loop.cnt_20ms >=20) //20ms
		{
			duty_20ms();
			Loop.cnt_20ms = 0;
		}
		if(Loop.cnt_50ms >=50) //50ms
		{
			duty_50ms();
			Loop.cnt_50ms = 0;
		}
		
		Loop.check_flag = 0;
	}
}
void duty1_Loop(void)
{
	if(Loop.check_flag == 1)
	{
		duty_1ms();  //1ms
		
		if(Loop.cnt_2ms >=2)   //2ms
		{
			duty1_2ms();
			Loop.cnt_2ms = 0;
		}
		if(Loop.cnt_5ms >=5)   //5ms
		{
			duty1_5ms();
			Loop.cnt_5ms = 0;
		}
		if(Loop.cnt_20ms >=20) //20ms
		{
			duty1_20ms();
			Loop.cnt_20ms = 0;
		}
		if(Loop.cnt_50ms >=50) //50ms
		{
			duty1_50ms();
			Loop.cnt_50ms = 0;
		}
		
		Loop.check_flag = 0;
	}
}


/*******************time_set mode1*******************/

void duty1_1ms()        //1ms
{}
void duty1_2ms()        //2ms
{v1_control();}
void duty1_5ms()        //5ms
{
  KeyContinuousCheck();
  SetMotorPwmDuty(); 
}
void duty1_20ms()        //20ms
{}
void duty1_50ms()        //50ms
{}
	
void duty_1ms()        //1ms
{
  ADC_COL();//采集
	
}

void duty_2ms()        //2ms
{
	if((chujie) && (chuku_flag!=1))
	{
		speed_L =0; 
		speed_R =0; 
	}
//	if((chujie_false) && (chuku_flag!=1))
//	{
//		speed_L =5; 
//		speed_R =5;
//	}
	v_control();
	ADC_Filter();//滑动滤波 影响
	APP_DataShow();
	
//		ADC_Scan();
	ADC_Value();
		
}

void duty_5ms()        //5ms
{
//	  get_mpu6050_accdata();
//  	get_mpu6050_gyro();
//	 mpu_imuUpdate(0.006);
	//get_mpu6050_gyro();
	 ERRor_Analysis();
	if(CyberData.adcL2<=300 && CyberData.adcR2<=300 &&(chuku_flag!=1)&&(ruku_flag!=2))//出界条件
	{		if(ADC[0]<5
		&&ADC[1]<5
		&&ADC[2]<5
		&&ADC[3]<5
		&&ADC[4]<5
		&&ADC[5]<5
		&&ADC[6]<5
		&&ADC[7]<5)
		chujie=1;//真出界保护
		else//假出界修正
			chujie_false=1;
	}
	if((chujie||chujie_false) && CyberData.adcL2>=1000 && CyberData.adcR2>=1000)//出界还原
  { chujie=0;
	chujie_false=0;}
	
	if(qidong_flag){
	    switch(MainStatus)
    {
    case zhidao:       //
		{
		zhidao_do();
			
//			huandao_judge();
		state_analyze();
		}
      break;
		
    case huandao:   //
		{Huandao_Fsm();}
      break;
		
		case wandao:   //
		{wandao_Fsm();}
      break;
		case lianxuwandao:   //
		{lianxuwandao_Fsm();}
      break;
		
		case ruku:   //
		{ruku_Fsm();}
      break;

		case sancha:       //
		{Sancha_Fsm();}
      break;
		
		case podao:   //
		{podao_Fsm();}
      break;
		
			case chuku:   //
		{chuku_Fsm();}
      break;
	}
}
	
	SetServoPwmDuty();
	SetMotorPwmDuty();
}

void duty_10ms()        //10ms
{
	if(mpu_gyro_y>-100 && mpu_gyro_y<100) mpu_gyro_y=mpu_gyro_y*0.001;
	y_angle+=0.0005*mpu_gyro_y;
	 KeyContinuousCheck();//按键长按
		time_clk++;
	
}

void duty_20ms()        //20ms
{
   
}

void duty_50ms()        //50ms
{
//get_mpu6050_accdata();
//	mpu_imuUpdate(0.006);
}
/*******************************************************************/

void state_analyze()
{
	/********************************防坡道误判***************************/
//	if(CyberData.adcM>1800)
// {
//	 EncoderData.leftLength=0;
//	 key_sancha=0;
// }
// 	 if(EncoderData.leftLength>15)
//	 key_sancha=1;
	
	
			/********************弯道***************************/
//  if((MainStatus!=wandao)
//	  &&(wandao_flag== 0) 
//	  &&(key_wandao==1)  
//	  &&(EncoderData.rightLength>1.5) 
//	  &&(((CyberData.adcLM >1700)
//	       &&(CyberData.adcLM < 2400)
//	       &&(CyberData.adcL>750)
//	       &&(CyberData.adcL<1650)
//	       &&(CyberData.adcR<350))
//      ||((CyberData.adcRM >1400)
//	       &&(CyberData.adcRM < 2450) 
//	       &&(CyberData.adcR>750)
//	       &&(CyberData.adcR<1650)
//	       &&(CyberData.adcL<350)))
//	  &&CyberData.adcM <1420)
//		{
//			Beep_Set_Time(150);
//			MainStatus= wandao;
//			last_lenth = EncoderData.rightLength;
//			CyberData.roadType = wandao_IN;
//			if(CyberData.adcLM < CyberData.adcRM)//左
//			wandao_flag =-1;
//			else
//				wandao_flag=1;
//		}
	
/************************出库******************************/
		
		if(ku==0)
        {
            youku=0;
            zuoku=1;
        }
        if(ku==1)
        {
            youku=1;
            zuoku=0;
        }
	if(chuku_flag == 1)
	{
		MainStatus= chuku;
		CyberData.roadType = CHUKU_BEGIN ;
	}
	/************************入库******************************/
		if((tube_1==0||tube_2==0) && g==1)
	{ruku_flag++;
		huandaovar.huandao_flag=1;
	EncoderData.rightLength=0;
		//usetime=time_clk;
	g=0;
	}
			if(ruku_flag==1&&EncoderData.rightLength>=2.5&&ku==0)//左库
	{
		MainStatus= ruku;
	}
		if(ruku_flag==2&&EncoderData.rightLength>=1.8&&ku==1)//右库
	{
		MainStatus= ruku;
	}
	/************************环岛状态******************************/
//	//	if((chuku_flag!=1) &&(key_huandao==1) && (huandao_in_flag == 0) && (CyberData.adcM<3000) && ((CyberData.adcL >2000) || (CyberData.adcR >2000)) && _abs(CyberData.adcRM-CyberData.adcLM)>=800)//左环
//	
//	if((chuku_flag!=1) &&(key_huandao==1) 
//		&& (huandaovar.huandao_flag!=1)
//	  && (CyberData.adcM2>2000) 
//	  && ((CyberData.adcL >500) || (CyberData.adcR >350)) 
//	  && (((CyberData.adcRM>1900)&&(CyberData.adcLM>=1200)) || ((CyberData.adcLM>=1900)&&(CyberData.adcRM>=1100)))
//	  )//左环		
//    {
//			EncoderData.rightLength = 0;
//			Beep_Set_Time(150);
//			if((CyberData.adcR-CyberData.adcL)>=0)
//			huandao_in_flag = -1;//右环
//			else
//			huandao_in_flag= 1;//左环
//		}
//	
//	
//		//if((huandao_in_flag == 1 || huandao_in_flag==-1)&& EncoderData.rightLength>=4.60 &&huandaovar.huandao_flag != 1 &&CyberData.adcM>=1750 && (CyberData.adcL>3200 || CyberData.adcR>3200 )&& (CyberData.adcLM >3400 || CyberData.adcRM >3400))
//		if((huandao_in_flag == 1 || huandao_in_flag==-1) 
//			&& EncoderData.rightLength>=3.60 
//		  && (_abs(CyberData.adcLM-CyberData.adcRM)<400)
//		  )
//		{
//			huandaovar.huandao_flag=1;
//			Beep_Set_Time(150);
//		  MainStatus= huandao;
//			EncoderData.leftLength  = 0;
//		EncoderData.rightLength = 0;
//		 CyberData.roadType=HUANDAO_IN;
//		}//环岛
		huandao_judge();


/********************直角弯***************************/	

if(EncoderData.leftLength-last_lenthL>3&&zhijiaowan!=1 && _abs(ADC[0]-ADC[4])>25 && ((ADC[0]>ADC[4] && ADC[5]>ADC[7]+10)||(ADC[0]<ADC[4] && ADC[5]<ADC[7]-10 )))
{
	zhijiaowan = 1;
	last_lenthL = EncoderData.leftLength;
}
if(zhijiaowan == 1) //左弯：3.45左轮 4.3右轮 右弯：4.2左轮 3.3右轮
{
	if(EncoderData.leftLength-last_lenthL>3.4) 
	{zhijiaowan = 0;
	last_lenthL=EncoderData.leftLength;
	}
}
/********************三叉***************************/	
		//&& (CyberData.adcL<2000)&&(CyberData.adcR<2000)
		if(
//			(chuku_flag!=1) 
//			&&(key_sancha==1) 
//		  &&(EncoderData.leftLength>10)
//		  &&(EncoderData.rightLength> 0.1) 
	//	  (SanchaVar.sancha_flag== 0) 
//		  (key_sancha==1)
//		&&(zhijiaowan !=1)
////		  &&(EncoderData.rightLength>18)
//		  &&( ADC[1]> ADC[0])&&(ADC[1]>= (ADC[2]-5))
//		  &&(ADC[3]> (ADC[2]-5)) 
//		  &&/*(ADC[3]>= ADC[4]-5)*/ (ADC[3]>= ADC[4]-10)
//		  &&(((ADC[0]<35)&&(ADC[0]>0)&&(ADC[4]>=12)&&(ADC[4]<=71) &&(ADC[3]>15) 
//		   &&(ADC[3]<=63)&&(ADC[1]<40)&&(ADC[1]>10))  
//		  ||((ADC[0]<65)&&(ADC[0]>=10)&&(ADC[4]>=0)&&(ADC[4]<40) )
//		  &&(ADC[1]>15) &&(ADC[1]<60)&&(ADC[3]<40)&&(ADC[3]>10))  
//		  &&(ADC[2]<35)
//		  &&(ADC[2]>=12)
//      &&(dianganqiangdu<200)/*&&	(dianganqiangdu>50)	*/
//		  &&_abs(wrong4)<30
//		  &&_abs(ADC[5]-ADC[7])<27
//		  &&ADC[6]>=45
         SANCHA_CONDITION_L_1 
			 &&SANCHA_CONDITION_L_2
			 &&SANCHA_CONDITION_L_3
			 &&SANCHA_CONDITION_L_4
			 &&SANCHA_CONDITION_L_5
			 &&SANCHA_CONDITION_L_6
			 &&SANCHA_CONDITION_L_7
			 &&SANCHA_CONDITION_L_8
		  )
		{ if(SanchaVar.quantity <0)
			SanchaVar.quantity =1;
			Beep_Set_Time(150);
			MainStatus= sancha;
			SanchaVar.sancha_flag=-1;//-1为右
		EncoderData.rightLength=0;
			CyberData.roadType = SANCHA_IN ;
			if(SanchaVar.quantity==0)//过
			SanchaVar.sancha_flag=1;
		}
		
		
		/********************坡道***************************/	
if(y_angle<-7)
		{
			MainStatus= podao;
	EncoderData.rightLength=0;
		}
}