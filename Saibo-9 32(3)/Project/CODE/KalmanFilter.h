#ifndef __KALMAN_H
#define __KALMAN_H
#include "SEEKFREE_MPU6050.h"
#include "headfile.h"

#define ACC_Filter_NUM 2

typedef struct{
	int32 temp1;
	int32 temp2;
	int32 temp3;
	int16 ACC_Fliter_X[ACC_Filter_NUM];
    int16 ACC_Fliter_Y[ACC_Filter_NUM];
    int16 ACC_Fliter_Z[ACC_Filter_NUM];
} ACCFliterInfo;


typedef  struct{
	double filterValue;  //k-1时刻的滤波值，即是k-1时刻的值
	double kalmanGain;   //   Kalamn增益
	double A;   // x(n)=A*x(n-1)+u(n),u(n)~N(0,Q)
	double H;   // z(n)=H*x(n)+w(n),w(n)~N(0,R)
	double Q;   //预测过程噪声偏差的方差
	double R;   //测量噪声偏差，(系统搭建好以后，通过测量统计实验获得)
	double P;   //估计误差协方差
}KalmanInfo;



extern KalmanInfo kalmanInfo;
extern ACCFliterInfo ACCFliter;
extern double KalmanFilter(KalmanInfo* kalmanInfo, double lastMeasurement);
extern void Data_filter_ACC(ACCFliterInfo *acc);
#endif