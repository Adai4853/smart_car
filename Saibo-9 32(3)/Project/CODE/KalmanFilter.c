#include "KalmanFilter.h"
#include "headfile.h"
#include "SEEKFREE_MPU6050.h"
//KalmanInfo kalmanInfo;
double predictValue;
double preValue;
/**
* @brief Init_KalmanInfo   初始化滤波器的初始值
* @param info  滤波器指针
* @param Q 预测噪声方差 由系统外部测定给定
* @param R 测量噪声方差 由系统外部测定给定
*/

KalmanInfo kalmanInfo = {1,1,10,0.001,0.001,0};
//{
//  .A = 1,
//  .H = 1,
//  .P = 10,
//  .Q = 0.001,
//  .R = 0.001,
//  .filterValue = 0,
//};

ACCFliterInfo ACCFliter ={0,0,0,{0},{0},{0}};
//{
//	.temp1 = 0,
//	.temp2 = 0,
//	.temp3 = 0,
//};

double KalmanFilter(KalmanInfo* kalmanInfo, double lastMeasurement)
{
	//预测下一时刻的值
	 predictValue = kalmanInfo->A* kalmanInfo->filterValue;   //x的先验估计由上一个时间点的后验估计值和输入信息给出，此处需要根据基站高度做一个修改
	
	//求协方差
	kalmanInfo->P = kalmanInfo->A*kalmanInfo->A*kalmanInfo->P + kalmanInfo->Q;  //计算先验均方差 p(n|n-1)=A^2*p(n-1|n-1)+q
	 preValue = kalmanInfo->filterValue;  //记录上次实际坐标的值
 
	//计算kalman增益
	kalmanInfo->kalmanGain = kalmanInfo->P*kalmanInfo->H / (kalmanInfo->P*kalmanInfo->H*kalmanInfo->H + kalmanInfo->R);  //Kg(k)= P(k|k-1) H’ / (H P(k|k-1) H’ + R)
	//修正结果，即计算滤波值
	kalmanInfo->filterValue = predictValue + (lastMeasurement - predictValue)*kalmanInfo->kalmanGain;  //利用残余的信息改善对x(t)的估计，给出后验估计，这个值也就是输出  X(k|k)= X(k|k-1)+Kg(k) (Z(k)-H X(k|k-1))
	//更新后验估计
	kalmanInfo->P = (1 - kalmanInfo->kalmanGain*kalmanInfo->H)*kalmanInfo->P;//计算后验均方差  P[n|n]=(1-K[n]*H)*P[n|n-1]
 
	return  kalmanInfo->filterValue;
}

void Data_filter_ACC(ACCFliterInfo *acc1)
{
	int16 i;
	
	acc1->ACC_Fliter_X[0] = acc2.x;
	acc1->ACC_Fliter_Y[0] = acc2.y;
	acc1->ACC_Fliter_Z[0] = acc2.z;
	for(i =0; i < ACC_Filter_NUM; i++)
    {
		acc1->temp1 += acc1->ACC_Fliter_X[i];
		acc1->temp2 += acc1->ACC_Fliter_Y[i];
		acc1->temp3 += acc1->ACC_Fliter_Z[i];
	}
	accRaw.x = (float)acc1->temp1 / (float)ACC_Filter_NUM;
	accRaw.y = (float)acc1->temp2 / (float)ACC_Filter_NUM;
	accRaw.z = (float)acc1->temp3 / (float)ACC_Filter_NUM;
	for(i = 0;i < ACC_Filter_NUM - 1; i++)
	{
		acc1->ACC_Fliter_X[ACC_Filter_NUM-1-i] = acc1->ACC_Fliter_X[ACC_Filter_NUM-2-i];
		acc1->ACC_Fliter_Y[ACC_Filter_NUM-1-i] = acc1->ACC_Fliter_Y[ACC_Filter_NUM-2-i];
		acc1->ACC_Fliter_Z[ACC_Filter_NUM-1-i] = acc1->ACC_Fliter_Z[ACC_Filter_NUM-2-i];
	}
}
//******Kalman??******//
//-------------------------------------------------------
static  float Q_angle=0.001, Q_gyro=0.001, R_angle=10, dt=0.006;
  //Q??,??????
static float Pk[2][2] = { {1, 0}, {0, 1 }};
  
static float Pdot[4] ={0,0,0,0};

static float q_bias=0, angle_err, PCt_0, PCt_1, E, K_0, K_1, t_0, t_1;
//-------------------------------------------------------