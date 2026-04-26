	#include "LANE_DECISION.h"
	#include "headfile.h"
	extern InrcPidNode slpid;
	extern InrcPidNode srpid;
	extern PosiPidNode mpid;
	extern PosiPidNode epid;
	extern int g;
  int decision=0;
	extern  float wrong_1;
	//extern int AD_G_Left,AD_G_LeftM,AD_G_Middle,AD_G_RightM,AD_G_Right;
	extern int zhidao_flag;
	extern int zhidao_F2;
	_SANCHAVAR_ SanchaVar;//判断三叉状态机的剩余个数是否大于1
	_HUANDAOVAR_ huandaovar;//判断环岛顺序
	extern MainStatusNode MainStatus;
	int time_num=20;
	extern float motospeed;
	float pcontrol=8.5;
	float last_err;
	int backup = 0;
	float last_lenthL;
float adc_error_last=0;
float adsum_error=0;
float ad_curr;
int shizi_F = 0;
	int SanchaQuantitySurplus(void)
	{
	if(SanchaVar.quantity >= 1)
	{
		return _itrue;//有剩余
	}
	else
	{
		return _ifalse;//无剩余
	}
	}
	/*******************直道执行*************************/
	void zhidao_do(void){
	moto = motospeed;
 /*十字*/
	if(EncoderData.rightLength>3&&(ADC[0]>=95&&ADC[4]>=95&&ADC[1]>=90&&ADC[3]<50)
		||(ADC[0]>=85&&ADC[4]>=85&&ADC[1]>90&&ADC[3]<40))
		/*(( ADC[3]>=80&&ADC[4]>=95 && (ADC[1]<85))&&( ADC[0]>=80&&ADC[4]>=85 && ADC[3]<40))||dianganqiangdu>=350*/ 	
	{
		shizi_F=1;
		//key_sancha=0;
	g=1;
	EncoderData.leftLength=0;
	zhijiaowan = 0;
	last_lenthL=0;
	}

		if(dianganqiangdu>290)//入环岛
		{
      key_sancha=0;
			EncoderData.leftLength=0;
			ad_curr=0-wrong4;//error_curr=expc - curr
			adsum_error+=ad_curr;
			if(adsum_error>30)
	{ adsum_error=30;}
	else if(adsum_error<-30)
	{ adsum_error=-30;}
			error1=KP*ad_curr+KI*adsum_error+KD*(ad_curr-adc_error_last);
			// kp* error_curr + kd *(error_curr - error_last)
			adc_error_last=ad_curr;//error_last
//		error1=_ilimit(error1+35*(1-2*decision),-150,150);
	error1=_ilimit(error1,-150,150);
//		error1= CalcPosiPidOut(&epid,0,wrong4);
		}
		else
		{
			last_err=error1;
			/*if(EncoderData.leftLength> 5)*/ key_sancha = 1;
			if((ADC[5] + ADC[7])>30&&(ADC[5] + ADC[7])<50) wrong4 = 1.5*wrong4;
			if((ADC[5] + ADC[7]) < 30) wrong4 = last_wrong1;/*30*/
	    else last_wrong1 = wrong4;
			ad_curr=0-wrong4;//error_curr=expc - curr
			adsum_error+=ad_curr;
			if(adsum_error>30)
	{ adsum_error=30;}
	else if(adsum_error<-30)
	{ 	adsum_error=-30;}
			error1=KP*ad_curr+KI*adsum_error+KD*(ad_curr-adc_error_last); // kp* error_curr + kd *(error_curr - error_last)
			adc_error_last=ad_curr;//error_last
	error1=last_err+_ilimit(error1-last_err,-9,9);
		error1=_ilimit(error1,-150,150);
		}
		//error1=Filter_error(error1);
//		error1= CalcPosiPidOut(&epid,0,wrong4);
		if(_abs(wrong4)>=15)
		AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
		else{
	 speed_R = moto ;
	 speed_L = moto ;
			
		}
		if(shizi_F) 
		{
			key_sancha = 0;
			if(EncoderData.leftLength>3.5)
			{
				shizi_F = 0;
			}
		
		}
	ServoPwm.servo_delta_duty=(int)(error1); 

	}

	/***********************三叉状态机*********************/
	void Sancha_Fsm(void)
	{
	switch(CyberData.roadType)
	{
		case SANCHA_IN :
		{ 
//			key_sancha=0;
			moto = 15;//speed_L = moto ;speed_R = moto ;
			if(SanchaVar.sancha_flag == -1) 
{
	ServoPwm.servo_delta_duty = (SanchaVar.sancha_flag)*60;
//	if(EncoderData.rightLength>1.3) ServoPwm.servo_delta_duty = (SanchaVar.sancha_flag)*120;//time_num-- 15速度右拐
	if(/*EncoderData.rightLength>0.9*/EncoderData.rightLength>0.1) ServoPwm.servo_delta_duty = (SanchaVar.sancha_flag)*120;//time_num-- 15速度右拐
}
		else ServoPwm.servo_delta_duty = (SanchaVar.sancha_flag)*150;//time_num--
		AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
		SetServoPwmDuty();
		SetMotorPwmDuty();
			if((EncoderData.rightLength>1.3&&SanchaVar.sancha_flag == 1)||(EncoderData.rightLength>1.5
				&&SanchaVar.sancha_flag == -1))//if(time_num== 0)
				CyberData.roadType =SANCHA__INSIDE;
		}
			break;
		case SANCHA__INSIDE :
		{
			moto = 25;
			//epid.kp= _ilimit((wrong1*wrong1*0.129+130)*0.01,0.1,4);
			
			wrong1= 120.0*(invSqrt(2*CyberData.adcL2) - invSqrt(2*CyberData.adcR2))/(invSqrt(2*CyberData.adcL2) + invSqrt(2*CyberData.adcR2));
	if((ADC[5] + ADC[7]) <=26 ) wrong1 = SANCHAlast_wrong1;
	else SANCHAlast_wrong1 = wrong1;
			error1= CalcPosiPidOut(&mpid,0,wrong1);
			
		ServoPwm.servo_delta_duty = (int)(error1);
		AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
		SetServoPwmDuty();
		SetMotorPwmDuty();
			if(dianganqiangdu>230)
				CyberData.roadType =SANCHA__OUT;
		}
		break;
	
		case SANCHA__OUT :
		{
			MainStatus = zhidao;
			SanchaVar.quantity--;
			key_sancha=0;
			SanchaVar.sancha_flag=0;
			EncoderData.leftLength=0;
			EncoderData.rightLength=0;
			CyberData.roadType =SANCHA_IN;
		}
		break;
	}	
	}
	/***********************出库状态机*********************/
void chuku_Fsm(void)
{
  switch(CyberData.roadType)
  {
  case CHUKU_BEGIN :
  { 
   moto=15;
   ServoPwm.servo_delta_duty = 120*(zuoku-youku);
    AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
   if((EncoderData.rightLength>3&&(zuoku==1))||(EncoderData.rightLength>2&&(youku==1))){
    MainStatus = zhidao;
    zhidao_do();
   AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
     chuku_flag=0;}
  }break;
 }
}
