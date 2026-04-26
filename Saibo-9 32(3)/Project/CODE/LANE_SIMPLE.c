#include "headfile.h"
_WANDAOVAR_ wandaoVar;
extern MainStatusNode MainStatus;
extern InrcPidNode slpid;
extern InrcPidNode srpid;
extern PosiPidNode mpid;
extern PosiPidNode epid;
float last_lenth=0;
int wandao_flag =0;
float kp_w=1.06;
//extern float kp_s;


void wandao_do(void)
{
	kep_16 = (int)(epid.kp*100);

	error1= CalcPosiPidOut(&mpid,0,wrong4);
    moto = 25;

	ServoPwm.servo_delta_duty = (int)(error1);
	AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
		
}

void lianxuwandao_do(void)
{
	ServoPwm.servo_delta_duty = 0.7*(int)(CalcPosiPidOut(&epid,0, wrong1));
    moto = 20;
		SetServoPwmDuty();
		SetMotorPwmDuty();
}

void wandao_Fsm(void){
	switch(CyberData.roadType)
	{
		case wandao_IN :
		{
			wandao_do();
			if(((EncoderData.rightLength-last_lenth)>1.5)&&(((CyberData.adcLM >CyberData.adcRM) && CyberData.adcRM > 650) || ((CyberData.adcLM <CyberData.adcRM) && CyberData.adcLM > 650) || CyberData.adcM>1250 || (CyberData.adcR>1900) || (CyberData.adcL>1900))&&(_abs(wrong1)<=22) )
			{
				MainStatus = zhidao;
				EncoderData.rightLength=0;
				wandao_flag = 0;			}
			  
		}
			break;
	}
}	

void lianxuwandao_Fsm(void){
	switch(CyberData.roadType)
	{
		case lianxuwandao_IN :
		{
			lianxuwandao_do();
			if(((CyberData.adcLM >CyberData.adcRM) && CyberData.adcRM > 600) && ((CyberData.adcLM <CyberData.adcRM) && CyberData.adcLM > 600))
				MainStatus = zhidao;
		}
			break;
	}
}	
//void shizi_do(void)
//{
//	error1=CalcPosiPidOut(&mpid,0, wrong1);
//	error2 = 200- 0.1*CyberData.adcM;
////	error2=_ilimit(kp_s*error2,25,150);
//	if(CyberData.adcLM < CyberData.adcRM)
//	error2=-error2;
//	moto=30;
//	if(EncoderData.rightLength < 4.1)
//		error2 = error1;
////	if(((CyberData.adcLM <300)&& (CyberData.adcRM<500)) || ((CyberData.adcRM <300)&& (CyberData.adcLM<500)) || (_abs(wrong1)<25) && (EncoderData.rightLength > 4.1) && (EncoderData.rightLength < 12.2))
//// {
////	 wrong1=_ilimit(wrong1,30,70);
////	if(CyberData.adcLM >CyberData.adcRM)
////	wrong1=-wrong1;
//// }
////	error1=CalcPosiPidOut(&mpid,0, wrong1);
//	ServoPwm.servo_delta_duty = (int)(error2);
//	AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
//		
//}
//void shizi_Fsm(void)
//{
//	switch(CyberData.roadType)
//	{
//		case shizi_IN :
//		{
//			shizi_do();
//			if((((CyberData.adcL > 3450) && (CyberData.adcR < 3500)) || ((CyberData.adcR > 3450) &&  (CyberData.adcL < 3500))) && (EncoderData.rightLength>12.2) && (CyberData.adcM > 1000))
//				{MainStatus = zhidao;
//					EncoderData.rightLength=0;}	
//		}
//			break;
//	}
//}
void podao_Fsm(void)
{
	moto=20;
	error1=CalcPosiPidOut(&mpid,0, wrong4);
	ServoPwm.servo_delta_duty = (int)(error1);
	if(EncoderData.rightLength>=8)
	{MainStatus = zhidao;
	y_angle=0;}
}