#ifndef __usart_h
#define __usart_h
#include "headfile.h"

void ANOTC_Send(int16 stara,int16 sreal);
void ANOTC_Send1(void);
void ANOTC_Send2(int16 stara,int16 sreal,int16 sleal,int16 syeal);
void ANOTC_Send3(uint16 stara,uint16 sreal,uint16 sleal,uint16 data1,uint16 data2);
void ANOTC_Send_int16(uint8 user_ad,uint8 len,int16 *datarx);
void ANOTC_Send_int162(uint8 user_ad,uint8 len,int16 *datarx);
void ANOTC_Send4(int16 stara,int16 sreal,int16 sleal,int16 syeal,int16 ubk1,int16 ubk2,int16 ubk3,int16 ubk4);
#endif
