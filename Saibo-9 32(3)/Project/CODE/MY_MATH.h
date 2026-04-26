/*
 * @Description: 
 * @FilePath: /MY/APP/Function/Math.h
 * @Author: Wei Zhou
 * @Github: https://github.com/zromyk
 * @Date: 1970-01-01 08:00:00
 * @LastEditors: Wei Zhou
 * @LastEditTime: 2020-04-21 20:08:55
 * @Copyright: Copyright © 2017 muyiro. All rights reserved.
 */

#ifndef __MYMATH_H
#define __MYMATH_H
#include "headfile.h"
//#include <stdint.h>

#define MYMATH_TAN_MAP_RES          (0.003921569f)     /* (smallest non-zero value in table) */
#define MYMATH_RAD_PER_DEG          (0.017453293f)
#define MYMATH_TAN_MAP_SIZE         (256)
#define MYMATH_PI                   (3.1415926f)
#define MYMATH_PI_HALF              (1.5707963f)
#define MYMATH_SQRT_2PI 			(2.506628275f)

#define MYMATH_ONE_PI               MYMATH_PI
#define MYMATH_TWO_PI               (2.0 * MYMATH_PI)
#define MYMATH_ANGLE_UNIT           (MYMATH_TWO_PI / 10.0)

#define myMath_pow(a)               ((a)*(a))
#define myMath_3_norm(x,y,z)        (myMath_sqrt(my_pow((x)) + myMath_pow((y)) + myMath_pow((z))))
#define myMath_2_norm(x,y)          (myMath_sqrt(my_pow((x)) + myMath_pow((y))))

#define _abs(x)         			((x) > 0 ? (x) : (-(x)))
#define _max(x, y)      			(((x) > (y)) ? (x) : (y))    //maximum value
#define _min(x, y)      			(((x) < (y)) ? (x) : (y))    //minimum value

#define _iinc(i, a, b)  			(i <= _imax(a, b) && i >= _imin(a, b)) //判断 i 在a,b之间
#define _iexc(i, a, b)  			(i > _imax(a, b) || i < _imin(a, b))   //判断 i 不在a,b之间
#define _ninc(i, a, b)  			(i >= a && i <= b)

#define _iiabs(x)       			(((int)(x) > 0) ? (int)(x) : (-(int)(x)))  //求绝对值
#define _iidif(x, y)    			_iiabs((int)(x - y))    //求差

#define _limit(a, b, c) 				(a > b ? (a < c ? a : c) : b) //注意：b < c

float   	myMath_sqrt(float number);
float   	myMath_fast_atan2(float y, float x);
float   	myMath_atan(float x, float y);
float  		myMath_mx_sin(float rad);
float  		myMath_sin(float rad);
float   	myMath_cos(float rad);
float   	myMath_linear_interpolation(float range[], float interpolation[], float in, uint8 length); //range 必须从小到大

void		myMath_delay(long t);
uint8		myMath_iDigits(int num);
uint16	myMath_power(uint8 m, uint8 n);
float 		myMath_fast_exp(float x);
float 		_ifabs(float number);

/*数学部分*/
#define TRUE                (1)                                           //真
#define FALSE               (0)                                           //假
#define PII                 (3.14159265358979323846)                      //圆周率
#define _itrue              (1)                                           //真
#define _ifalse             (0)                                           //假
#define _ilimit( a, b, c )  ((a) < (b) ? (b) : ((a) > (c) ? (c) : (a)))   //限幅 a原始 b小 c大
#define _imax( x, y )       ( ((x) > (y)) ? (x) : (y) )                   //最大值
#define _imin( x, y )       ( ((x) < (y)) ? (x) : (y) )                   //最小值
#define _imid( a, b, c)     ((a-b) * (b-c) > 0?b:((b-a) * (a-c) > 0?a:c)) //中间值
#define _iiabs(x)           (((int)(x) > 0) ? (int)(x) : (-(int)(x)))     //整数绝对值
#define _iidif(x,y)         _iiabs((int)(x - y))                          //差值?
#define _ninc( i, a, b)     (i >= a && i <= b)

#define _abs(x)                     ((x) > 0 ? (x) : (-(x)))//绝对值

#define COUNT_CYCLE     (0.004f)     //定时器周期

#define M_PI_F          (3.1415926f)  // pi
#define RAD_TO_ANGLE (57.29578f)   // 弧度制转角度制
#define ACC_GRAVITY     (9.80665f)    // 重力加速度

extern int time_num2;
extern float motospeed;
extern float pcontrol;
float invSqrt(float x);
extern void rangelimitInt(int* x, int min, int max);//幅度限制整型
extern void rangelimitFloat(float* x, float min, float max);//幅度限制浮点型
#endif

