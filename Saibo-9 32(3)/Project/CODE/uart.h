/*
 * uart.h
 *
 *  Created on: 2022��4��2��
 *      Author: Qu tongxue
 */

#ifndef UART_H_
#define UART_H_

#include "headfile.h"

extern void Data_sent_imuRAW(int16 acc_x, int16 acc_y, int16 acc_z, int16 gyro_x, int16 gyro_y, int16 gyro_z);
extern void Data_sent_euler(float roll, float pitch, float yaw);
extern void Data_sent_imuUnit(float acc_x, float acc_y, float acc_z, float gyro_x, float gyro_y, float gyro_z);
extern void ANO_DT_send_int32(uint8 user_ad, uint8 len, int32 *data);
extern void ANO_vsync(void);
#endif /* UART_H_ */
