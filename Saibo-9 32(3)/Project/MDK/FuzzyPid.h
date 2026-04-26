/*
 * FuzzyPid.h
 *
 *  Created on: 2022年5月7日
 *      Author: Qu tongxue
 */

#ifndef CODE_FUZZYPID_H_
#define CODE_FUZZYPID_H_

#include "common.h"

typedef enum
{
    NB = 0,
    NM,
    NS,
    ZO,
    PS,
    PM,
    PB,

    NUM_F = 7,
}DoMEnum;

//例如：
//FuzzyPidNode FuzzyGyro=
//{
//        .kp = 260.0f,
//        .ki = 0.0f,
//        .kd = 0.4f,
//
//        .UV_dp=0.6,    //delta_p的论域 需要手动初始化赋值
//        .UV_di=0.6,    //delta_i的论域 需要手动初始化赋值
//        .UV_dd=0.6,    //delta_d的论域 需要手动初始化赋值
//};

//模糊PID参数结构体
//使用前先初始化部分参数
typedef struct
{
    float kp;
    float ki;
    float kd;

    float UV_dp;    //delta_p的论域 需要手动初始化赋值
    float UV_di;    //delta_i的论域 需要手动初始化赋值
    float UV_dd;    //delta_d的论域 需要手动初始化赋值

    float UV_e;     //E 的论域 需要手动初始化赋值
    float UV_ec;    //EC的论域 需要手动初始化赋值

    float delta_p;     //模糊结算出的kp
    float delta_i;     //模糊结算出的ki
    float delta_d;     //模糊结算出的kd

    float kp_f;     //模糊结算出的kp
    float ki_f;     //模糊结算出的ki
    float kd_f;     //模糊结算出的kd

    float error_curr;   //当前误差（e_0）
    float error_last;   //上一次误差(e_1)
    float sum_error;    //误差和

    float e_set[NUM_F];      //输入模糊子集
    float ec_set[NUM_F];     //输入模糊子集

    float MSHP_E[2];      //E模糊化隶属度
    float MSHP_EC[2];     //EC模糊化隶属度
    uint8 index_E[2];     //E模糊化隶属度值
    uint8 index_EC[2];    //EC模糊化隶属度值

    float dp_table[NUM_F][NUM_F];      //delta_p模糊规则表
    float di_table[NUM_F][NUM_F];      //delta_p模糊规则表
    float dd_table[NUM_F][NUM_F];      //delta_p模糊规则表

}FuzzyPidNode;

extern void FuzzyPid_init(FuzzyPidNode *pid);
extern float FuzzyPidout(FuzzyPidNode *pid, float expc, float curr);

#endif /* CODE_FUZZYPID_H_ */
