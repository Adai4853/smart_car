/*********************************************************************************************************************
 * COPYRIGHT NOTICE
 * ä¸­å›½è®¡é‡å¤§å­¦.èµ›åšæ™ºèƒ½è½¦å®žéªŒå®¤
 * All rights reserved.
 * @file            uart.c
 * @author          Xiangyu Li
 * @Software        ADS v1.2.2
 * @Target core     TC364DP
 * @date            2021-1-1
 ********************************************************************************************************************/
#include "common.h"
#include "beep.h"

int16 beeptime = 0;

void Beep_Init(void)
{
    gpio_mode(P7_2,1);
	  P72=0;
}

void Beep_Set_Time(int16 time_ms)
{
    beeptime = time_ms;
    P72=1;
}
//¸Ãº¯Êý·ÅÖÃÖÐ¶Ï
void Beep_End(void)
{
    if(beeptime > 0)
    {
        beeptime--;
    }
    else if(beeptime == 0)
    {
        P72=0;
        beeptime = -1;
    }
}
