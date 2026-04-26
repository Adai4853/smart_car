#include "upupup.h"
unsigned char h;
short int pst[9];
	extern int adc[6][5]; //采集的数组
  extern int ave[6]; 
void Data_Send_Init (void)
{
    pst[0] = (short int)ave[0];
    pst[1] = (short int)adc[0][0];
//    pst[2] = (short int)  0 ;
//    //pst[3] = (short int) PathPlan.STtime;
//    pst[4] = (short int) PathPlan.SpeedOut;
//    pst[5] = (short int) BeaconInfo.beacon_x;
//    pst[6] = (short int) BeaconInfo.beacon_y;
//    pst[7] = (short int) PathPlanInit.RightOut;
//    pst[8] = (short int) PathPlanInit.LeftOut;

}

void Data_Send_Computer (short int *pst, uint8 x)
{
    unsigned char _cnt = 0;
    unsigned char sum = 0;
    unsigned char data_to_send[23];
    data_to_send[_cnt++] = 0xAA;
    data_to_send[_cnt++] = 0xAA;
    data_to_send[_cnt++] = x;
    data_to_send[_cnt++] = 0;
    data_to_send[_cnt++] = (unsigned char) (pst[0] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[0];
    data_to_send[_cnt++] = (unsigned char) (pst[1] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[1];
    data_to_send[_cnt++] = (unsigned char) (pst[2] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[2];
    data_to_send[_cnt++] = (unsigned char) (pst[3] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[3];
    data_to_send[_cnt++] = (unsigned char) (pst[4] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[4];
    data_to_send[_cnt++] = (unsigned char) (pst[5] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[5];
    data_to_send[_cnt++] = (unsigned char) (pst[6] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[6];
    data_to_send[_cnt++] = (unsigned char) (pst[7] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[7];
    data_to_send[_cnt++] = (unsigned char) (pst[8] >> 8);
    data_to_send[_cnt++] = (unsigned char) pst[8];

    data_to_send[3] = _cnt - 4;
    sum = 0;
    for (h= 0; h< _cnt; h++)
        sum += data_to_send[h];

    data_to_send[_cnt++] = sum;

    for (h= 0; h< _cnt; h++)
       uart_putchar(DEBUG_UART,data_to_send[h] ); //printf("%c", data_to_send[h]);
}