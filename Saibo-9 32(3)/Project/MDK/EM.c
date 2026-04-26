#include "headfile.h"
#include "common.h"

int dianganqiangdu;
extern int16 ADC[8];
int16 data2[10];
int16 data3[7];
int AD_max[8]={10,10,10,10,10,10,10,10};
int AD_min[8]={1000,1000,1000,1000,1000,1000,1000,1000};
//int32 AD_MinValue1[8] = {50,50,50,50,50,50,50,50};//四路电感最小值
//int32 AD_MaxValue1[8] = {2500,2500,2500,2500,2500,2500,2500,2500}; //四路电感最大值
////int32 AD_MinValue[8] = {50,50,50,50,50,50,50,50};//四路电感最小值
////int32 AD_MaxValue[8] = {1000,1000,1000,1000,1000,1000,1000,1000}; //四路电感最大值

//void ADC_Normalization(int AD_Sensor[])//AD值归一化
//{
//    float AD_Normalized[8];
//    for(i=0;i<8;i++)
//    {
//        AD_Normalized[i]=(float)(AD_Sensor[i]-AD_MinValue[i])/(float)(AD_MaxValue[i]-AD_MinValue[i]);
//        if(AD_Normalized[i]<=0.0)
//        {
//            AD_Normalized[i]=0.001;
//        }
//        if(AD_Normalized[i]>1.0)
//        {
//            AD_Normalized[i]=1.0;
//        }
//        AD_Normalized[i]=100 * AD_Normalized[i];  //AD[i]归一化后的值，0-100之间
//        adc[i]=AD_Normalized[i];
//    }
//}
void ADC_Normalization1(int AD_Sensor[])//AD值归一化
{
    float AD_Normalized[8];
    for(i=0;i<8;i++)
    {
        AD_Normalized[i]=(float)(AD_Sensor[i]-ADC_MIN[i])/(float)(ADC_MAX[i]-ADC_MIN[i]);
        if(AD_Normalized[i]<=0.0)
        {
            AD_Normalized[i]=0.001;
        }
        if(AD_Normalized[i]>1.0)
        {
            AD_Normalized[i]=1.0;
        }
        AD_Normalized[i]=99 * AD_Normalized[i]+1;  //AD[i]归一化后的值，0-100之间
        ADC[i]=AD_Normalized[i];
    }
}

