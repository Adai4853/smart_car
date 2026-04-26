/*
 * FuzzyPid.c
 *
 *  Created on: 2022年5月7日
 *      Author: Qu tongxue
 */

#include "FuzzyPid.h"
#include "My_Math.h"

//                   EC：NB    NM    NS    ZO    PS    PM    PB     E：
//float XXrule[7][7] = { PB, PB, PB, PB, PS, ZO, ZO,  //NB
//                       PB, PB, PB, PM, PS, ZO, NS,  //NM
//                       PB, PM, PM, PS, ZO, NS, NS,  //NS
//                       PM, PM, PS, ZO, NS, NM, NM,  //ZO
//                       PS, PS, ZO, NS, NM, NM, NB,  //PS
//                       PS, ZO, NS, NM, NB, NB, NB,  //PM
//                       ZO, ZO, NS, NB, NB, NB, NB}; //PB

/*!
  * @brief    模糊PID，E和EC模糊表设置
  * @return   none
  * @param    *pid        : PID结构体
  *           E_Universe  : 误差论域
  *           EC_Universe : 误差增量论域
  * @note     注意此处输入为误差！一般来说我们的期望误差与误差增量都是0，论域对称分布
  * @see      略
  */
static void FuzzyPid_EECSet(float *e_set, float *ec_set, float E_Universe, float EC_Universe)
{
    uint8 i;

    for(i=0;i<NUM_F;i++){
        e_set[i] =E_Universe * (-1 + (float)i/3);   //此处一定要加FLOAT强转，不然i/3得整形一定有问题
        ec_set[i]=EC_Universe* (-1 + (float)i/3);
    }
}
/*!
  * @brief    模糊PID，模糊规则表设置
  * @return   none
  * @param    *Table,      :待设置的规则表
  *           Universe     :相应的论域
  * @note     注意此处输入为误差！一般来说我们的期望误差与误差增量都是0，论域对称分布
  * @see      略
  */
static void FuzzyPid_TableSet(float *Table, float Universe)
{
    uint8 i,j;
    uint8 temp;
    float set[NUM_F];

    for(i=0;i<NUM_F;i++)
        set[i]=Universe * (-1 + (float)i/3);//求取NB等值

    for(i=0;i<NUM_F;i++)
        for(j=0;j<NUM_F;j++){
            temp = *(Table+i*NUM_F+j);      //读取规则表设定值
            *(Table+i*NUM_F+j) = set[temp]; //将设定真实值付给规则表
        }
}
/*!
  * @brief    模糊PID初始化
  * @return   none
  * @param    FuzzyPidNode *pid 模糊PID结构体
  *           float kp          基础kp
  *           float ki          基础ki
  *           float kd          基础kd
  * @note
  * @see      初始化前，请先将各个rule以及结构体中的UV论域初始化
  */
void FuzzyPid_init(FuzzyPidNode *pid)
{
    FuzzyPid_TableSet(&(pid->dp_table[0][0]), pid->UV_dp); //插入你的规则表
    FuzzyPid_TableSet(&(pid->di_table[0][0]), pid->UV_di);
    FuzzyPid_TableSet(&(pid->dd_table[0][0]), pid->UV_dd);

    FuzzyPid_EECSet(&(pid->e_set[0]), &(pid->ec_set[0]), pid->UV_e, pid->UV_ec); /*E/EC模糊化规则*/
}

/*!
  * @brief    模糊PID，E（EC）模糊化，隶属度计算
  * @return   none
  * @param    qvalue       : 模糊化的值（E/EC）
  *           *membership  : 隶属度
  *           *index       : 隶属度值
  *           *Set         : E(EC)模糊表
  * @note     注意此处输入为误差！一般来说我们的期望误差与误差增量都是0
  * @see      计算out时内部调用
  */
static void membership_cal(float qvalue, float *membership, uint8 *index, float *Set)
{
    if(qvalue < Set[NB])
    {
        index[0]=index[1] = NB;
        membership[0]=membership[1]=1;
    }
    else if((qvalue >= Set[NB]) && (qvalue < Set[NM]))
    {
        index[0] = NB;
        index[1] = NM;
        membership[0] = (qvalue - Set[NB]) / (Set[NM] - Set[NB]);        //三角隶属度计算
        membership[1] = (Set[NM] - qvalue) / (Set[NM] - Set[NB]);
    }
    else if((qvalue >= Set[NM]) && (qvalue < Set[NS]))
    {
        index[0] = NM;
        index[1] = NS;
        membership[0] = (qvalue - Set[NM]) / (Set[NS] - Set[NM]);        //三角隶属度计算
        membership[1] = (Set[NS] - qvalue) / (Set[NS] - Set[NM]);
    }
    else if((qvalue >= Set[NS]) && (qvalue < Set[ZO]))
    {
        index[0] = NS;
        index[1] = ZO;
        membership[0] = (qvalue - Set[NS]) / (Set[ZO] - Set[NS]);        //三角隶属度计算
        membership[1] = (Set[ZO] - qvalue) / (Set[ZO] - Set[NS]);
    }
    else if((qvalue >= Set[ZO]) && (qvalue < Set[PS]))
    {
        index[0] = ZO;
        index[1] = PS;
        membership[0] = (qvalue - Set[ZO]) / (Set[PS] - Set[ZO]);        //三角隶属度计算
        membership[1] = (Set[ZO] - qvalue) / (Set[PS] - Set[ZO]);
    }
    else if((qvalue >= Set[PS]) && (qvalue < Set[PM]))
    {
        index[0] = PS;
        index[1] = PM;
        membership[0] = (qvalue - Set[PS]) / (Set[PM] - Set[PS]);        //三角隶属度计算
        membership[1] = (Set[PM] - qvalue) / (Set[PM] - Set[PS]);
    }
    else if((qvalue >= Set[PM]) && (qvalue < Set[PB]))
    {
        index[0] = PM;
        index[1] = PB;
        membership[0] = (qvalue - Set[PM]) / (Set[PB] - Set[PM]);        //三角隶属度计算
        membership[1] = (Set[PB] - qvalue) / (Set[PB] - Set[PM]);
    }
    else if(qvalue >= Set[PB])
    {
        index[0]=index[1] = PB;
        membership[0]=membership[1]=1;
    }
}

float FuzzyPidout(FuzzyPidNode *pid, float expc, float curr)
{
    float E, EC;
    float ei;
    float out;

    pid ->error_curr = expc - curr;

    E = pid->error_curr;                    //误差
    EC = pid->error_curr - pid->error_last; //误差增量
    pid->sum_error += pid->error_curr;

    ei=pid->sum_error;

    membership_cal(E, pid->MSHP_E, pid->index_E, pid->e_set);       //计算误差隶属度
    membership_cal(EC, pid->MSHP_EC, pid->index_EC, pid->ec_set);   //计算误差增量隶属度

    /*模糊推理与清晰化*/
    pid->delta_p = (pid->MSHP_E[0] * pid->MSHP_EC[0] * pid->dp_table[pid->index_E[0]][pid->index_EC[0]] +
                    pid->MSHP_E[0] * pid->MSHP_EC[1] * pid->dp_table[pid->index_E[0]][pid->index_EC[1]] +
                    pid->MSHP_E[1] * pid->MSHP_EC[0] * pid->dp_table[pid->index_E[1]][pid->index_EC[0]] +
                    pid->MSHP_E[1] * pid->MSHP_EC[1] * pid->dp_table[pid->index_E[1]][pid->index_EC[1]] );

    pid->delta_d = (pid->MSHP_E[0] * pid->MSHP_EC[0] * pid->dd_table[pid->index_E[0]][pid->index_EC[0]] +
                    pid->MSHP_E[0] * pid->MSHP_EC[1] * pid->dd_table[pid->index_E[0]][pid->index_EC[1]] +
                    pid->MSHP_E[1] * pid->MSHP_EC[0] * pid->dd_table[pid->index_E[1]][pid->index_EC[0]] +
                    pid->MSHP_E[1] * pid->MSHP_EC[1] * pid->dd_table[pid->index_E[1]][pid->index_EC[1]] );

    pid->delta_i = (pid->MSHP_E[0] * pid->MSHP_EC[0] * pid->di_table[pid->index_E[0]][pid->index_EC[0]] +
                    pid->MSHP_E[0] * pid->MSHP_EC[1] * pid->di_table[pid->index_E[0]][pid->index_EC[1]] +
                    pid->MSHP_E[1] * pid->MSHP_EC[0] * pid->di_table[pid->index_E[1]][pid->index_EC[0]] +
                    pid->MSHP_E[1] * pid->MSHP_EC[1] * pid->di_table[pid->index_E[1]][pid->index_EC[1]] );

    //此处取绝对值因为智能车一般都是双向误差调整，所以P和I的模糊化需要对称处理，D是误差变化率所以不需要绝对值
    //3 2 1 0 1 2 3 而并非 -3 -2 -1 0 1 2 3
    pid->kp_f = pid->kp * (_abs(pid->delta_p) + 1);
    pid->ki_f = pid->ki * (_abs(pid->delta_i) + 1);
    pid->kd_f = pid->kd * (pid->delta_d + 1);

    out = pid->kp_f * E + pid->ki_f * ei + pid->kd * EC;    //结果结算

    pid->error_last = pid->error_curr;       //上一次误差赋值

    return out;
}
