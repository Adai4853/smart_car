#ifndef ___ENC_H_
#define ___ENC_H_
#include "headfile.h"

#define RADIUS_OF_ROUN      (0.03f)                            // 车轮的半径
#define GEAR_PROPOR         (30.0f / 68.0f)                    // 编码器齿轮和车轮齿轮的比例
#define POOR_SPEED          (1)                                // 减速比
#define CIRCUM_OF_ROUN      (2.0f * M_PI_F * RADIUS_OF_ROUN)   // 车轮的周长
#define LINE_OF_CODER       (512.0f)                          // 编码器的线数

/*结构体的声明*/
//编码器结构体
typedef struct
{
  int leftEncoder;
  int rightEncoder;

  float leftLength;//单位m
  float rightLength;//单位m
}EncoderDataNode;

/*外部变量的声明*/
extern EncoderDataNode EncoderData;

/*函数的声明*/
extern void EncoderInit(void);
extern void EncoderClear(void);
extern void EncoderDataGet(void);

#endif