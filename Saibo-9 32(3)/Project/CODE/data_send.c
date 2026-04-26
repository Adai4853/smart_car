include "data_send.h"
int h;
short int pst[9];
void Data_Send_Init (void)
{
//    pst[0] = (short int)  *SpeedwayMotion.MotorCtrl.wheel1_pwm ;
//    pst[1] = (short int) *SpeedwayMotion.MotorCtrl.wheel2_pwm;
//    pst[2] = (short int)  PathPlanStatus ;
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
    for (unsigned char h = 0; h < _cnt; h++)
        sum += data_to_send[h];

    data_to_send[_cnt++] = sum;

    for (unsigned char h = 0; h < _cnt; h++)
//        printf("%c", data_to_send[h]);
}