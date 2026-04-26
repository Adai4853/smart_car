#include "headfile.h"
//快速计算开方
#define N 10
AdcDataNode AdcData;
CyberDataCfgNode CyberData;
DataShowNode DataShow;
extern MainStatusNode MainStatus;
//extern int AD_G_Left,AD_G_LeftM,AD_G_Middle,AD_G_RightM,AD_G_Right,AD_G_Left2,AD_G_Middle2,AD_G_Right2;

int16 i,j,temp;
//int AD_min[8]={12};//电感最小位置值
//int AD_max[8]={3558};//电感最大位置值
int16 ave[6]={0}; 
int16 adc_wow[8];
int16 ADC[8]={0,0,0,0,0,0,0,0};
//int16 ADC_MAX[8]={2405,2411,1890,2411,2405,2432,2322,2432}; //四路电感最大值
//int16 ADC_MAX[8]={2454,2683,2540,2683,2454,2604,2481,2604}; //四路电感最大值
//int16 ADC_MAX[8]={2146,2104,2350,2485,2494,2469,2500,2195}; //四路电感最大值
int16 ADC_MAX[8]={1744,2528,1485,2481,1531,2501,2471,2653}; //四路电感最大值
int16 ADC_MIN[8]={0,0,0,0,0,0,0,0};//四路电感最小值
float error1=0;
float error2=0;
float wrong_1=0;
float wrong1=0;
float wrong2=0;
int error_sum[11];
	int sum_err;
#define FILTER_N1 4
float filter_err[FILTER_N1+1];
int filter_buf_ad[FILTER_N1+1];
	void ADC_COL(void)
{
		AdcData.left   = adc_once(ADC_P05,ADC_12BIT);//adc1	
		AdcData.LM     = adc_once(ADC_P03,ADC_12BIT);//adc2
		AdcData.middle = adc_once(ADC_P02,ADC_12BIT);//adc3
		AdcData.RM     = adc_once(ADC_P01,ADC_12BIT);//adc4
		AdcData.Right  = adc_once(ADC_P00,ADC_12BIT);//adc5
	
	  AdcData.right2  = adc_once(ADC_P13,ADC_12BIT);//adc8
	  AdcData.middle2 = adc_once(ADC_P15,ADC_12BIT);//adc7
	  AdcData.left2   = adc_once(ADC_P14,ADC_12BIT);//adc6
   }//采集
	
	 char code coe[10] = {1,2,3,4,5,6,7,8,9,10};//加权系数表
	 char code sum_coe =55;
	 char c=0;
	 int16 value_buf[6][10];


#define FILTER_N 5
int filter_buf[9][FILTER_N + 1];
int Filter(int filter_value,int numb) {
  int i;
  int filter_sum[9] = {0};
  filter_buf[numb][FILTER_N] = filter_value;
  for(i = 0; i < FILTER_N; i++) {
    filter_buf[numb][i] = filter_buf[numb][i + 1]; // 所有数据左移，低位仍掉
    filter_sum[numb] += (i+1)*filter_buf[numb][i]/3;//权重
  }
  return (int)(filter_sum[numb] / FILTER_N);
}

void ADC_Filter(void){
//  	CyberData.adcL  =  Med_Avg_Filter(ADC_P05);
//	CyberData.adcLM = Med_Avg_Filter(ADC_P03);
//	CyberData.adcM  = Med_Avg_Filter(ADC_P02);
//	CyberData.adcRM = Med_Avg_Filter(ADC_P01);
//	CyberData.adcR  = Med_Avg_Filter(ADC_P00);
//	
//	CyberData.adcL2  = Med_Avg_Filter(ADC_P14);
//	CyberData.adcM2  = Med_Avg_Filter(ADC_P15);
//	CyberData.adcR2  = Med_Avg_Filter(ADC_P13);
//	
//	CyberData.adcL  = Filter(CyberData.adcL,0);
//	CyberData.adcLM = Filter(CyberData.adcLM,1);
//	CyberData.adcM  = Filter(CyberData.adcM,2);
//	CyberData.adcRM = Filter(CyberData.adcRM,3);
//	CyberData.adcR  = Filter(CyberData.adcR,4);
//	
//	CyberData.adcL2  = Filter(CyberData.adcL2,5);
//	CyberData.adcM2  = Filter(CyberData.adcM2,6);
//	CyberData.adcR2  = Filter(CyberData.adcR2,7);
	
  CyberData.adcL  = Filter(AdcData.left,0);
	CyberData.adcLM = Filter(AdcData.LM,1);
	CyberData.adcM  = Filter(AdcData.middle,2);
	CyberData.adcRM = Filter(AdcData.RM,3);
	CyberData.adcR  = Filter(AdcData.Right,4);
	
	CyberData.adcL2  = Filter(AdcData.left2,5);
	CyberData.adcM2  = Filter(AdcData.middle2,6);
	CyberData.adcR2  = Filter(AdcData.right2,7);
	
	
	adc_wow[0] =  CyberData.adcL;
	adc_wow[1]=  CyberData.adcLM;
	adc_wow[2]=CyberData.adcM  ;
	adc_wow[3]= CyberData.adcRM ;
	adc_wow[4]= CyberData.adcR  ;
	adc_wow[5]= CyberData.adcL2;
	adc_wow[6]= CyberData.adcM2;
	adc_wow[7] = CyberData.adcR2;
}


//void ADC_Filter(void){
//	static int sum_t = 0;
//	sum_t++;
//	if(sum_t<5)
//	{
//	CyberData.adcL  += (AdcData.left);
//	CyberData.adcLM += (AdcData.LM);
//	CyberData.adcM  += (AdcData.middle);
//	CyberData.adcRM += (AdcData.RM);
//	CyberData.adcR  += (AdcData.Right);
//	
//	CyberData.adcL2  += (AdcData.left2);
//	CyberData.adcM2  += (AdcData.middle2);
//	CyberData.adcR2  += (AdcData.right2);
//	}
//	else{
//	CyberData.adcL  = Filter(CyberData.adcL,0)/5;
//	CyberData.adcLM = Filter(CyberData.adcLM,1)/5;
//	CyberData.adcM  = Filter(CyberData.adcM,2)/5;
//	CyberData.adcRM = Filter(CyberData.adcRM,3)/5;
//	CyberData.adcR  = Filter(CyberData.adcR,4)/5;
//	
//	CyberData.adcL2  = Filter(CyberData.adcL2,5)/5;
//	CyberData.adcM2  = Filter(CyberData.adcM2,6)/5;
//	CyberData.adcR2  = Filter(CyberData.adcR2,7)/5;
//	
//	adc_wow[0] =  CyberData.adcL;
//	adc_wow[1]=  CyberData.adcLM;
//	adc_wow[2]=CyberData.adcM  ;
//	adc_wow[3]= CyberData.adcRM ;
//	adc_wow[4]= CyberData.adcR  ;
//	adc_wow[5]= CyberData.adcL2;
//	adc_wow[6]= CyberData.adcM2;
//	adc_wow[7] = CyberData.adcR2;
//	sum_t=0;
//	}
//}

void APP_DataShow(void){
	DataShow.left1 =  CyberData.adcL  ;
	DataShow.LM1   =  CyberData.adcLM ;
	DataShow.middle1 =CyberData.adcM  ;
	DataShow.RM1    = CyberData.adcRM ;
	DataShow.Right1 = CyberData.adcR  ;
	
	DataShow.left2 = CyberData.adcL2;
	DataShow.middle2 = CyberData.adcM2;
	DataShow.right2 = CyberData.adcR2;
	
	for(i=0;i<8;i++)
	data2[i] = ADC[i];
	data2[8] = (int)MainStatus;
	data2[9] = (int)(100*error1);
	data3[0] = (int)(100*EncoderData.rightLength);
	data3[1] = (int)(100*EncoderData.leftLength);
}


void ADC_Value()
{
	ADC_Normalization1(adc_wow);
	dianganqiangdu=ADC[0]+ADC[1]+ADC[2]+ADC[3]+ADC[4];
}

void ADC_Scan(void)
{

     for(j=0;j<8;j++)
   {	
//     for(i=0;i<1000;i++)  
//     {       
       if(adc_wow[j] > AD_max[j]) 
	   	 AD_max[j] = adc_wow[j];
       if(adc_wow[j] < AD_min[j])
       AD_min[j] = adc_wow[j];
//     }
  }
//	 if(AD_max[0]>AD_max[4])
//	 {ADC_MAX[0]=AD_max[0];
//	 ADC_MAX[4]=AD_max[0];}
//	 else
//	 {ADC_MAX[0]=AD_max[4];
//	 ADC_MAX[4]=AD_max[4];}
//	 if(AD_max[1]>AD_max[3])
//	 {ADC_MAX[1]=AD_max[1];
//	 ADC_MAX[3]=AD_max[1];}
//	 else
//	 {ADC_MAX[1]=AD_max[3];
//	 ADC_MAX[3]=AD_max[3];}
//	 if(AD_max[5]>AD_max[7])
//	 { ADC_MAX[5]=AD_max[5];
//	 ADC_MAX[7]=AD_max[5];}
//	 else
//	 {ADC_MAX[5]=AD_max[7];
//	 ADC_MAX[7]=AD_max[7];}

//	 ADC_MAX[6]=AD_max[6];
//	 ADC_MAX[2]=AD_max[2];
//	 
//	 if(AD_min[0]<AD_min[4])
//	 {ADC_MIN[0]=AD_min[0];
//	 ADC_MIN[4]=AD_min[0];}
//	 else
//	 {ADC_MIN[0]=AD_min[4];
//	 ADC_MIN[4]=AD_min[4];}
//	 if(AD_min[1]<AD_min[3])
//	 {ADC_MIN[1]=AD_min[1];
//	 ADC_MIN[3]=AD_min[1];}
//	 else
//	 {ADC_MIN[1]=AD_min[3];
//	 ADC_MIN[3]=AD_min[3];}
//	 if(AD_min[5]<AD_min[7])
//	 {ADC_MIN[5]=AD_min[5];
//	 ADC_MIN[7]=AD_min[5];}
//	 else
//	 {ADC_MIN[5]=AD_min[7]; 
//	 ADC_MIN[7]=AD_min[7];}
//	 
//	 ADC_MIN[6]=AD_min[6];
//	 ADC_MIN[2]=AD_min[2];
}

/*************电感中位值滤波***********/

int Filter1(int16 ad_val) {
  int i, j;
  int filter_temp, filter_sum = 0;
  
 filter_buf_ad[FILTER_N] = ad_val;
  for(i = 0; i < FILTER_N1; i++) {
    filter_buf_ad[i] = filter_buf_ad[i+1];
    
  }
  // 采样值从小到大排列（冒泡法）
  for(j = 0; j < FILTER_N1 - 1; j++) {
    for(i = 0; i < FILTER_N1 - 1 - j; i++) {
      if(filter_buf_ad[i] > filter_buf_ad[i + 1]) {
        filter_temp = filter_buf_ad[i];
        filter_buf_ad[i] = filter_buf_ad[i + 1];
        filter_buf_ad[i + 1] = filter_temp;
      }
    }
  }
  // 去除最大最小极值后求平均
  for(i = 1; i < FILTER_N1 - 1; i++) filter_sum += filter_buf_ad[i];
  return filter_sum / (FILTER_N1 - 2);
}

/*************error中位值滤波***********/
float Filter_error(int16 err_val) {
  int i, j;
  float filter_temp, filter_sum = 0;
  
 filter_err[FILTER_N] = err_val;
  for(i = 0; i < FILTER_N1; i++) {
    filter_err[i] = filter_err[i+1];
    
  }
  // 采样值从小到大排列（冒泡法）
  for(j = 0; j < FILTER_N1 - 1; j++) {
    for(i = 0; i < FILTER_N1 - 1 - j; i++) {
      if(filter_err[i] > filter_err[i + 1]) {
        filter_temp = filter_err[i];
        filter_err[i] = filter_err[i + 1];
        filter_err[i + 1] = filter_temp;
      }
    }
  }
  // 去除最大最小极值后求平均
  for(i = 1; i < FILTER_N1 - 1; i++) filter_sum += filter_err[i];
  return filter_sum / (FILTER_N1 - 2);
}

int ave_fil(int16 filter_value,int numb)
{
	int16 ave_ad[5][8];
	int16 avee;
	int16 sum=0;
	ave_ad[4][numb] = filter_value;
  for(i = 0; i < FILTER_N1; i++) {
    ave_ad[i][numb] = ave_ad[i + 1][numb]; // 所有数据左移，低位仍掉
  }
	
	
    for (j=0;j<5;j++)
    {
      if(ave_ad[j][numb]>ave_ad[j+1][numb])
      {
        temp = ave_ad[j][numb];
        ave_ad[j][numb] = ave_ad[j+1][numb];
        ave_ad[j+1][numb]  = temp;
      }
    }
  //冒泡排序
	
	
    sum = ave_ad[1][numb] + ave_ad[2][numb] + ave_ad[3][numb];//去掉首尾
    avee = (unsigned int)(sum/3);
		return avee;
}//中值滤波

//#define N 5
unsigned int Med_Avg_Filter(int place)
{
    unsigned int count, i, j, temp;
    unsigned int value_buf[N];
    int  ad_sum= 0;
    //采样N次
    for( count = 0; count < N; count++ )
    {
        value_buf[count] = adc_once(place,ADC_12BIT);
    }
/*=========================冒泡排序升序==========================*///舍弃最大值和最小值   
    for( j = 0; j < N - 1; j++ )
    {
        for( i = 0; i < N - j - 1; i++ )
        {
            if( value_buf[i] > value_buf[i + 1] )
            {
                temp = value_buf[i];
                value_buf[i] = value_buf[i + 1];
                value_buf[i + 1] = temp;
            }
        }
    }
    //求中间项的和
    for( count = 1; count < N - 1; count++ )
    {
        ad_sum+= value_buf[count];
    }
    return (ad_sum/( N -2 ));
}

