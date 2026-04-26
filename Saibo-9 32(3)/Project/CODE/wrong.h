#ifndef __BALANCE_
#define __BALANCE_

#include "headfile.h"

//extern int16 AD_min[8];//电感最小位置值
//extern int16 AD_max[8];//电感最大位置值
extern int16 i,j,temp;

extern int16 ave[6];
extern int16 ADC[8]; //采集的数组
extern float error1;
extern float error2;
extern float wrong1;
extern float wrong2;
extern int16 ADC_MAX[8];
extern int16 ADC_MIN[8];

/*结构体的定义*/
typedef struct
{
  //电磁数据
  int adcL;
	int adcLM;
  int adcM;
  int adcRM;
	int adcR;
	int adcL2;
	int adcR2;
	int adcM2;
  float ElectroErr;
  
  //陀螺仪数据
  float pitchA;
  float pitchG;
  float yawA;

  //编码器数据
  float roadLength;

  //权重数据
  int power;
  int control;
  float powercoe;
  float controlcoe;

  //道路数据
  int roadType;
  float deviation;

  //期望速度
  int expectspeed;
}CyberDataCfgNode;

//ADC结构体
typedef struct
{
  int left;
	int LM;
  int middle;
	int RM;
  int Right;
	int left2;
	int middle2;
	int right2;
}AdcDataNode;

typedef struct
{
  int16 left1;
	int16 LM1;
  int16 middle1;
	int16 RM1;
  int16 Right1;
	int16 left2;
	int16 middle2;
  int16 right2;
}DataShowNode;

/*外部变量的声明*/
extern AdcDataNode AdcData;
extern CyberDataCfgNode CyberData;
extern DataShowNode DataShow;

/*外部函数的声明*/
void ADC_Scan(void);
void ADC_COL(void);
//void filter(void);
void ADC_Value(void);
int Filter(int filter_value,int numb);
//int ave_fil(int16 filter_value,int numb);
void ADC_Filter(void);
void APP_DataShow(void);
float Filter_error(int16 err_val);
int Filter1(int16 ad_val);
int ave_fil(int16 filter_value,int numb);
unsigned int Med_Avg_Filter(int place);
#endif