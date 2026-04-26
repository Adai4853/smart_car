/*********************************************************************************************************************
 * COPYRIGHT NOTICE
 * 涓浗璁￠噺澶у.璧涘崥鏅鸿兘杞﹀疄楠屽
 * All rights reserved.
 * @file            uart.h
 * @author          Xiangyu Li
 * @Software        ADS v1.2.2
 * @Target core     TC364DP
 * @date            2021-1-1
 ********************************************************************************************************************/
#ifndef beep_h
#define beep_h

#include "common.h"
#include "headfile.h"

void Beep_Init(void);
void Beep_Set_Time(int16 time_ms);
void Beep_End(void);//该函数放置中断
#endif


