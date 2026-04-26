#include "fuzzy.h"
#include "MY_MATH.h"
//                   EC：NB    NM    NS    ZO    PS1    PM    PB     E：
//float XXrule[7][7] = { PB, PB, PB, PB, PS1, ZO, ZO,  //NB
//                       PB, PB, PB, PM, PS1, ZO, NS,  //NM
//                       PB, PM, PM, PS1, ZO, NS, NS,  //NS
//                       PM, PM, PS1, ZO, NS, NM, NM,  //ZO
//                       PS1, PS1, ZO, NS, NM, NM, NB,  //PS1
//                       PS1, ZO, NS, NM, NB, NB, NB,  //PM
//                       ZO, ZO, NS, NB, NB, NB, NB}; //PB
    float e_set[NUM_F];      //输入模糊子集
    float ec_set[NUM_F];     //输入模糊子集

    float MSHP_E[2];      //E模糊化隶属度
    float MSHP_EC[2];     //EC模糊化隶属度
    int index_E[2];     //E模糊化隶属度值
    int index_EC[2];    //EC模糊化隶属度值

//    float dp_table[NUM_F][NUM_F];      //delta_p模糊规则表
//    float di_table[NUM_F][NUM_F];      //delta_p模糊规则表
//    float dd_table[NUM_F][NUM_F];      //delta_p模糊规则表
		
		float dp_table[NUM_F][NUM_F] =
        {//  EC：NB  NM  NS  ZO  PS  PM  PB   E：
                {PB, PB, PM, PM, PS1, PS1, PS1}, //NB
                {PM, PM, PM, PS1, PS1, PS1, PS1}, //NM
                {PS1, PS1, PS1, ZO, ZO, ZO, ZO}, //NS
                {ZO, ZO, ZO, ZO, ZO, ZO, ZO}, //ZO
                {ZO, ZO, ZO, NS, NS, NM, NM}, //PS1
                {NM, NS, NS, NM, NM, NM, NM}, //PM
                {NS, NS, NS, NM, NB, NB, NB}  //PB
        };

       float di_table[NUM_F][NUM_F] =
        {//  EC：NB  NM  NS  ZO  PS1  PM  PB   E：
                {NB, NB, NM, NM, NS, ZO, ZO}, //NB
                {NB, NB, NM, NS, NS, ZO, ZO}, //NM
                {NB, NM, NS, NS, ZO, PS1, PS1}, //NS
                {NM, NS, NS, ZO, PS1, PM, PM}, //ZO
                {NM, NS, ZO, PS1, PS1, PM, PB}, //PS1
                {ZO, ZO, PS1, PM, PM, PB, PB}, //PM
                {ZO, ZO, PS1, PM, PM, PB, PB}  //PB
        };

       float dd_table[NUM_F][NUM_F] =
        {//  EC：NB  NM  NS  ZO  PS1  PM  PB   E：
                {PS1, NS, NB, NB, NB, NM, PS1}, //NB
                {PS1, NS, NB, NM, NM, NS, ZO}, //NM
                {ZO, NS, NM, NM, NS, NS, ZO}, //NS
                {ZO, NS, NM, NM, NS, NS, ZO}, //ZO
                {ZO, ZO, ZO, ZO, ZO, ZO, ZO}, //PS1
                {PB, PS1, PS1, PS1, PS1, PS1, PB}, //PM
                {PB, PM, PM, PM, PM, PS1, PB}  //PB
        };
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
    int i;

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
    int i,j;
    int temp;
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
    FuzzyPid_TableSet(&(dp_table[0][0]), pid->UV_dp); //插入你的规则表
    FuzzyPid_TableSet(&(di_table[0][0]), pid->UV_di);
    FuzzyPid_TableSet(&(dd_table[0][0]), pid->UV_dd);

    FuzzyPid_EECSet(&(e_set[0]), &(ec_set[0]), pid->UV_e, pid->UV_ec); /*E/EC模糊化规则*/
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
static void membership_cal(float qvalue, float *membership, int *index, float *Set)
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
    else if((qvalue >= Set[ZO]) && (qvalue < Set[PS1]))
    {
        index[0] = ZO;
        index[1] = PS1;
        membership[0] = (qvalue - Set[ZO]) / (Set[PS1] - Set[ZO]);        //三角隶属度计算
        membership[1] = (Set[ZO] - qvalue) / (Set[PS1] - Set[ZO]);
    }
    else if((qvalue >= Set[PS1]) && (qvalue < Set[PM]))
    {
        index[0] = PS1;
        index[1] = PM;
        membership[0] = (qvalue - Set[PS1]) / (Set[PM] - Set[PS1]);        //三角隶属度计算
        membership[1] = (Set[PM] - qvalue) / (Set[PM] - Set[PS1]);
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

    membership_cal(E, MSHP_E, index_E, e_set);       //计算误差隶属度
    membership_cal(EC, MSHP_EC, index_EC, ec_set);   //计算误差增量隶属度

    /*模糊推理与清晰化*/
    pid->delta_p = (MSHP_E[0] * MSHP_EC[0] * dp_table[index_E[0]][index_EC[0]] +
                    MSHP_E[0] * MSHP_EC[1] * dp_table[index_E[0]][index_EC[1]] +
                    MSHP_E[1] * MSHP_EC[0] * dp_table[index_E[1]][index_EC[0]] +
                    MSHP_E[1] * MSHP_EC[1] * dp_table[index_E[1]][index_EC[1]] );

    pid->delta_d = (MSHP_E[0] * MSHP_EC[0] * dd_table[index_E[0]][index_EC[0]] +
                    MSHP_E[0] * MSHP_EC[1] * dd_table[index_E[0]][index_EC[1]] +
                    MSHP_E[1] * MSHP_EC[0] * dd_table[index_E[1]][index_EC[0]] +
                    MSHP_E[1] * MSHP_EC[1] * dd_table[index_E[1]][index_EC[1]] );

//    pid->delta_i = (MSHP_E[0] * MSHP_EC[0] * di_table[index_E[0]][index_EC[0]] +
//                    MSHP_E[0] * MSHP_EC[1] * di_table[index_E[0]][index_EC[1]] +
//                    MSHP_E[1] * MSHP_EC[0] * di_table[index_E[1]][index_EC[0]] +
//                    MSHP_E[1] * MSHP_EC[1] * di_table[index_E[1]][index_EC[1]] );

    //此处取绝对值因为智能车一般都是双向误差调整，所以P和I的模糊化需要对称处理，D是误差变化率所以不需要绝对值
    //3 2 1 0 1 2 3 而并非 -3 -2 -1 0 1 2 3
    pid->kp_f = pid->kp * (_abs(pid->delta_p) + 1);
    pid->ki_f = pid->ki * (_abs(pid->delta_i) + 1);
    pid->kd_f = pid->kd * (pid->delta_d + 1);

    out = pid->kp_f * E +/* pid->ki_f * ei + */pid->kd * EC;    //结果结算

    pid->error_last = pid->error_curr;       //上一次误差赋值

    return out;
}


FuzzyPidNode FuzzyDeg=  //{7.0,0.02,0,0.8,0,0,10,20}
{
         4.04,//kp
          0.00,//ki
          20,//kd
         0.8,  //delta_p的论域 需要手动初始化赋值UV_dp
         0,    //delta_i的论域 需要手动初始化赋值UV_di
         0,     //delta_d的论域 需要手动初始化赋值UV_dd
          10,    //E的论域 需要手动初始化赋值UV_e
          20,   //EC的论域 需要手动初始化赋值UV_ec
};

        