#include "headfile.h"
float wrong3=0;
float wrong4=0;
float k_middle=1;
extern  float wrong_1;
extern MainStatusNode MainStatus;
 int huandao_in_flag=0;
//extern int AD_G_Left,AD_G_LeftM,AD_G_Middle,AD_G_RightM,AD_G_Right; 
void ERRor_Analysis()
{
	float pow_err = 0.3f;
	k_middle=120-_ilimit(ADC[6],0,99);
	//wrong1= 25.0*(invSqrt(CyberData.adcL2) - invSqrt(CyberData.adcR2))/(invSqrt(CyberData.adcL2) + invSqrt(CyberData.adcR2));//左右水平电感开方差比和
	wrong1=(150.0*(invSqrt(CyberData.adcL) - invSqrt(CyberData.adcR2)))/(invSqrt(CyberData.adcL2) +invSqrt(CyberData.adcR2));
//  wrong1= (75*(invSqrt(ADC[5]) - invSqrt(ADC[7])))/(invSqrt(ADC[5]) +invSqrt(ADC[7]));
	//wrong2= 100.0*(_abs(invSqrt(CyberData.adcL) - invSqrt(CyberData.adcR))+pow_err*_abs(invSqrt(CyberData.adcLM) - invSqrt(CyberData.adcRM)))/(1+invSqrt(CyberData.adcL) + invSqrt(CyberData.adcR)+pow_err*(invSqrt(CyberData.adcLM) + invSqrt(CyberData.adcRM)));
	wrong3= (100.0*(invSqrt(CyberData.adcLM) - invSqrt(CyberData.adcRM)))/(invSqrt(CyberData.adcLM) + invSqrt(CyberData.adcRM));//左右水平电感分子开方
//	wrong4= ((70*(invSqrt(CyberData.adcL2) - invSqrt(CyberData.adcR2)))/(invSqrt(CyberData.adcL2) +invSqrt(CyberData.adcR2)));//左
//	wrong4= k_middle*((2.5*(invSqrt(ADC[5]) - invSqrt(ADC[7])))/(invSqrt(ADC[5]) +invSqrt(ADC[7])));//左
	wrong4= ((70*(invSqrt(ADC[5]) - invSqrt(ADC[7])))/(invSqrt(ADC[5]) +invSqrt(ADC[7])));//左

	if((ADC[5] + ADC[7]) < 30 ) wrong4 = last_wrong1;
	    else last_wrong1 = wrong4;
}