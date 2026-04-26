#include "headfile.h"
extern InrcPidNode slpid;
extern InrcPidNode srpid;
extern PosiPidNode mpid;
extern PosiPidNode epid;
extern PosiPidNode huan_pid;
extern MainStatusNode MainStatus;

//double KP=3.19; //2.5//v=25
//double KI=0.00; 
//double KD=20; //10
double KP=4.04; //1.9
double KI=0.00; //40
double KD=20;
int zuoku,youku,ku=1;
float kp_s=1.00;
float last_wrong1 = 0.00;
float SANCHAlast_wrong1 = 0.00;
int zhidao_F2=0;
int yuanhuan_Flag1=0,yuanhuan_Flag2=0,yuanhuan_Flag3=0,yuanhuan_Flag4=0;
int zuohuan=0,youhuan=0;
int yuanhuan_GUAI;
int jiaodu;
float Angle_gz;
int usetime;
int ruku_flag=0;
float duoji_error;
float cha,he,zhong;       //差比和
float cha1,he1;
float left,right;
extern int g;
/*************入库*************/
void ruku_Fsm(void)
{
	 if(EncoderData.rightLength>-6.4&&ku==0)
	 { speed_L=-8;
			 speed_R=-15;
   ServoPwm.servo_delta_duty = 130*(zuoku-youku);}
	 else if(EncoderData.rightLength>-6&&ku==1)
	 { speed_L=-8;
			 speed_R=-15;
   ServoPwm.servo_delta_duty = 120*(zuoku-youku);}
	 else if(EncoderData.rightLength>-9&&EncoderData.rightLength<-6&&ku==1)
	 {
		 			 speed_R=-15;
		 			 speed_L=-15;
		 ServoPwm.servo_delta_duty = 40*(zuoku-youku);
	 }
    else
			{
				speed_L=0;
				speed_R=0;
				SetMotorPwmDuty();
		   }
	}
//void huandao_judge()
//{
//    Angle_gz = yaw.angle;
//    yuanhuan_GUAI=85;
//    //////////////////////////////////////判断环岛//////////////////////////////////////////////////////////
//    if(huandaovar.huandao_flag&&dianganqiangdu>325/*dianganqiangdu>345*/&&yuanhuan_Flag1!=1&&ADC[2]>92/*&&(ADC[4]>90)&&(ADC[1]>90&&ADC[3]>90)*/)                              //第一阶段，检测到环岛，用切竖电感直接拐进去
//    {
//        yuanhuan_Flag1=1;//初步识别
//    }
//    if(dianganqiangdu<320&&yuanhuan_Flag1==1&&yuanhuan_Flag2!=1&&ADC[2]<yuanhuan_GUAI&&((ADC[0]>36&&ADC[4]<35&&ADC[1]>85)/*||(ADC[0]<10&&ADC[3]>85)*/))//即将出去，从这里进入环左岛
//    {
//        if(((ADC[1]+10)<=ADC[3]))
//        {
//					MainStatus= huandao;
//            yuanhuan_Flag2=1;
//            zuohuan=0;
//            youhuan=1;
//					EncoderData.rightLength=0;

//        }
//        if(((ADC[3]+10)<=ADC[1]))
//        {
//					MainStatus= huandao;
//            yuanhuan_Flag2=1;
//            zuohuan=1;
//            youhuan=0;
//					  EncoderData.rightLength=0;

//        }
//    }
//	}

	void huandao_judge()
{
    yuanhuan_GUAI=90;
    //////////////////////////////////////判断环岛//////////////////////////////////////////////////////////
    if(huandaovar.huandao_flag==1&&dianganqiangdu>385/*dianganqiangdu>345*/&&yuanhuan_Flag1!=1&&ADC[2]>92/*&&(ADC[4]>90)&&(ADC[1]>90&&ADC[3]>90)*/)                              //第一阶段，检测到环岛，用切竖电感直接拐进去
    {
        yuanhuan_Flag1=1;//初步识别
			moto = 15;
    }
     if(dianganqiangdu<380&&yuanhuan_Flag1==1&&yuanhuan_Flag2!=1&&ADC[2]<yuanhuan_GUAI&&((ADC[0]>40&&ADC[4]<35&&ADC[1]>85)||(ADC[4]>40&&ADC[0]<35&&ADC[3]>85))/*||(ADC[0]<10&&ADC[3]>85)*/)//即将出去，从这里进入环左岛
    {
//        if(((ADC[1]+8)<=ADC[3]))
			if(((ADC[0]-5)<=ADC[4]))
        {
					MainStatus= huandao;
            yuanhuan_Flag2=1;
            zuohuan=0;
            youhuan=1;
					EncoderData.rightLength=0;

        }
			if(((ADC[4]-5)<=ADC[0]))
        {
					MainStatus= huandao;
            yuanhuan_Flag2=1;
            zuohuan=1;
            youhuan=0;
					  EncoderData.rightLength=0;

        }
    }
	}
void Huandao_Fsm()
{
    //////////////////////////////环岛（左）////////////////////////////////////////////
    if(zuohuan==1)
    {
        if(yuanhuan_Flag1==1&&yuanhuan_Flag2==1&&yuanhuan_Flag3!=1)
        {
            if(ADC[2]<yuanhuan_GUAI)
            {
							moto = 20;
                ServoPwm.servo_delta_duty = 120;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
//                delay_ms(200);
							if(EncoderData.rightLength>1.3)
							{yuanhuan_Flag3=1;//打角进入环岛后
								EncoderData.rightLength=0;
							}
            }
        }
        if(yuanhuan_Flag3==1&&yuanhuan_Flag4==0)
        {
            if(dianganqiangdu>25)
            {
                wrong1= 170.0*(invSqrt(CyberData.adcL2) - invSqrt(CyberData.adcR2))/(invSqrt(CyberData.adcL2) + invSqrt(CyberData.adcR2));
//								if((ADC[5] + ADC[7]) <= 50 ) wrong1 = last_wrong1;
//								else last_wrong1 = wrong1;
							 
							  error1= CalcPosiPidOut(&mpid,0,wrong1);
		            ServoPwm.servo_delta_duty = (int)(error1);
							  moto= 20;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
							  
							if( EncoderData.rightLength>10.5&&EncoderData.rightLength<15.0) //第二阶段，进入环岛，切换回之前的权值
							{
								moto= 25;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
								 ServoPwm.servo_delta_duty = 90;
							}
//							if(EncoderData.rightLength>15&&EncoderData.rightLength<18)
//							{
//								error1=CalcPosiPidOut(&epid,0, wrong1);
//	              ServoPwm.servo_delta_duty = (int)(error1);
//							}
               if( EncoderData.rightLength>15 )      
                {
                yuanhuan_Flag1=0;
                yuanhuan_Flag2=0;
                yuanhuan_Flag3=0;
                yuanhuan_Flag4=0;
                zuohuan=0;
                youhuan=0;
								
								huandaovar.huandao_flag=0;	
							  MainStatus=zhidao;
								EncoderData.rightLength= 0;
									g=1;
									key_sancha=1;
                }
            }
            else
            {
//                duoji_error=-28;
							  ServoPwm.servo_delta_duty = 120;
						  	moto= 20;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
//							if(EncoderData.rightLength>14&&EncoderData.rightLength<18)
//							{
//								error1=CalcPosiPidOut(&epid,0, wrong1);
//	              ServoPwm.servo_delta_duty = (int)(error1);
//							}
               if( EncoderData.rightLength>15 )       //第二阶段，进入环岛，切换回之前的权值
                {
                yuanhuan_Flag1=0;
                yuanhuan_Flag2=0;
                yuanhuan_Flag3=0;
                yuanhuan_Flag4=0;
                zuohuan=0;
                youhuan=0;
								huandaovar.huandao_flag=0;
							  MainStatus=zhidao;
								EncoderData.rightLength= 0;
									g=1;
									key_sancha=1;
                }
            }
        }
//        if(yuanhuan_Flag4==1)
//        {
//            ServoPwm.servo_delta_duty= 60;     //预赛第一天450有点切 以固定舵机打角转一定角度
//					   moto= 30;
//						 AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
//            if( (jiaodu-60)>(int)Angle_gz )
//            {
//                yuanhuan_Flag1=0;
//                yuanhuan_Flag2=0;
//                yuanhuan_Flag3=0;
//                yuanhuan_Flag4=0;
//                zuohuan=0;
//                youhuan=0;
//							  MainStatus=zhidao;
//            }
//        }
    }
    //////////////////////////////简易环岛（右）////////////////////////////////////////////
    if(youhuan==1)
    { 
        if(yuanhuan_Flag1==1&&yuanhuan_Flag2==1&&yuanhuan_Flag3!=1)
        {
            if(ADC[2]<yuanhuan_GUAI)
            {
							if(EncoderData.rightLength>=0.00)
                ServoPwm.servo_delta_duty = -150;
//                delay_ms(200);
               // jiaodu=Angle_gz;
							if(EncoderData.rightLength>2.2 )
							{ yuanhuan_Flag3=1;
							  EncoderData.rightLength=0;}
            }
        }//打角
				
        if(yuanhuan_Flag3==1&&yuanhuan_Flag4==0)
        {
            if(dianganqiangdu>25)//前排电感在正常大小范围内
            {
//                wrong1= 170.0*(invSqrt(CyberData.adcL2) - invSqrt(CyberData.adcR2))/(invSqrt(CyberData.adcL2) + invSqrt(CyberData.adcR2));
			          error1= CalcPosiPidOut(&mpid,0,wrong4);
//							 if((ADC[5] + ADC[7]) <= 50 ) wrong1 = last_wrong1;
//								else last_wrong1 = wrong1;
		            ServoPwm.servo_delta_duty = (int)(error1);
							  moto= 25;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
								if( EncoderData.rightLength>9.5&&EncoderData.rightLength<11) //第二阶段，进入环岛，切换回之前的权值
							{
								moto= 25;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
								 ServoPwm.servo_delta_duty = -90;
							}
						/*if(EncoderData.rightLength>11&&EncoderData.rightLength<18)
							{
								error1=CalcPosiPidOut(&epid,0, wrong1);
	              ServoPwm.servo_delta_duty = (int)(error1);
							}*/
               else if( EncoderData.rightLength>11 )             //第二阶段，进入环岛，切换回之前的权值
                {
                yuanhuan_Flag1=0;
                yuanhuan_Flag2=0;
                yuanhuan_Flag3=0;
                yuanhuan_Flag4=0;
                zuohuan=0;
                youhuan=0;
								huandaovar.huandao_flag=0;
							  EncoderData.rightLength= 0;
							  MainStatus=zhidao;
									g=1;
									key_sancha=1;
                }
            }
            else
            {
//                duoji_error=28;
							  ServoPwm.servo_delta_duty =-120;
						  	moto= 25;
							  AckmDifSpeed(ServoPwm.servo_delta_duty,0,moto,&speed_L,&speed_R);
//							if(EncoderData.rightLength>14&&EncoderData.rightLength<18)
//							{
//								error1=CalcPosiPidOut(&epid,0, wrong1);
//	              ServoPwm.servo_delta_duty = (int)(error1);
//							}
							
							
                if( EncoderData.rightLength>11)       //第二阶段，进入环岛，切换回之前的权值
                {
                yuanhuan_Flag1=0;
                yuanhuan_Flag2=0;
                yuanhuan_Flag3=0;
                yuanhuan_Flag4=0;
                zuohuan=0;
                youhuan=0;
								huandaovar.huandao_flag=0;
							  MainStatus=zhidao;
								EncoderData.rightLength=0;
									g=1;
									key_sancha=1;
                }
            }
        }
//        if(yuanhuan_Flag4==1)
//        {
//            ServoPwm.servo_delta_duty= -60;//舵机输出
//					 speed_L = moto ;
//           speed_R = moto ;
//            if((jiaodu+60)<(int)Angle_gz)
//            {
//                yuanhuan_Flag1=0;
//                yuanhuan_Flag2=0;
//                yuanhuan_Flag3=0;
//                yuanhuan_Flag4=0;
//                zuohuan=0;
//                youhuan=0;
//            }
//        }
    }

}

