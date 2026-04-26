#include "ackerman.h"
#include "math.h"

//ACKERMAN AckmVar = {
//	.Ackm_k = 0.0016f,     //差速二次项系数 0.0001
//	.Ackm_differ = 0.007f, //差速一次项系数 45->0.0056  50->0.0070
//	.Ackm_width = 15.5f,   //车身宽度
//	.Ackm_length = 20.0f,  //车身长度
//	.Ackm_var = 1.0f,      //速度差原值0.85
//  .limit_rate = 70,
//};
ACKERMAN AckmVar ={0.0016f,0.007f,15.5f,20.0f,0.85f,70};
/*
* @func 阿克曼差速系统初始化
* @car_width(const float) 车辆宽度
* @car_length(const float) 车辆长度
* @ackm_k(const double) 系统差速系数
* @ackm_di(const float) 一次项系数
*/
void Ackm_init(const float car_width, const float car_length, const double ackm_k, const float ackm_di)
{
	AckmVar.Ackm_length = car_length;
	AckmVar.Ackm_k = ackm_k;
	AckmVar.Ackm_width = car_width;
	AckmVar.Ackm_differ = ackm_di;
}
/**/
float GetServoAngle(int servo_lsd)
{
  float initdirout = servo_lsd;
  float servo_angle;
  
  if (initdirout > 1 || initdirout < -1)
  {
    servo_angle = 45.0 / 180.0f * 3.14f*(initdirout / (150.0f*1.0f));
  }
  else 
  {
    servo_angle = 0.0f;
  }
  
  return servo_angle;
}
int GetServoOut(float angle)
{
  int servo_lsd;
  
  servo_lsd = (int)((angle * 180 * 400 * 1.0)/(45.0 * 3.14));
  
  return  servo_lsd;
}
/*
* @func 阿克曼差速系统
* @angle(const float) 转弯角度
* @sumerr(const int) 偏差
* @exspeed(const int) 两轮平均速度
* @get *ex_speed_l(int) 左轮期望速度
* @get *ex_speed_r(int) 右轮期望速度
*/
void AckmDifSpeed(const int servoout, const float sumerr, const int exspeed, float *ex_speed_l, float *ex_speed_r)
{
  float angle;
  float devspeed;
  angle = GetServoAngle(servoout);
  //AckmVar.Ackm_var = (AckmVar.Ackm_k*sumerr*sumerr + AckmVar.Ackm_differ*fabs(sumerr));
  AckmVar.Ackm_var = _ilimit(AckmVar.Ackm_var,0.0f,1.0f);
  devspeed = (AckmVar.Ackm_var * (exspeed * AckmVar.Ackm_width * tan(angle))/(AckmVar.Ackm_length));
  devspeed = _ilimit(devspeed,-exspeed*AckmVar.limit_rate/100,exspeed*AckmVar.limit_rate/100);
  if(devspeed < 0)
  {
    *ex_speed_l = (exspeed) - (devspeed*10.0f/100.0f);
    *ex_speed_r = (exspeed) + (devspeed*90.0f/100.0f);//内轮
  }
  else if(devspeed > 0)
  {
    *ex_speed_l = (exspeed) - (devspeed*90.0f/100.0f);//内轮
    *ex_speed_r = (exspeed) + (devspeed*10.0f/100.0f);
  }
  else
  {
    *ex_speed_l = (exspeed);
    *ex_speed_r = (exspeed);
  }
}
