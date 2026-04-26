#ifndef data_send_h
#define data_send_h
#include "headfile.h"
#include "common.h"


extern short int pst[9];
void Data_Send_Init(void);
void Data_Send_Computer(short int *pst,uint8 x);


#endif