/*
 * uart.c
 *
 *  Created on: 2022年4月2日
 *      Author: Qu tongxue
 */

//#include "zf_driver_uart.h"
#include "uart.h"
#include "headfile.h"
//数据拆分宏定义，在发送大于1字节的数据类型时，比如int16、float等，需要把数据拆分成单独字节进行发送
//16位拆分为2个8位，32位拆分成4个8为，float则先转换为int型再进行传输
#define BYTE0(dwTemp) ( *( (char *)(&dwTemp) ) ) /*!< uint32 数据拆分 byte0 */
#define BYTE1(dwTemp) ( *( (char *)(&dwTemp) + 1) ) /*!< uint32 数据拆分 byte1 */
#define BYTE2(dwTemp) ( *( (char *)(&dwTemp) + 2) ) /*!< uint32 数据拆分 byte2 */
#define BYTE3(dwTemp) ( *( (char *)(&dwTemp) + 3) ) /*!< uint32 数据拆分 byte3 */

/**  发送数据缓存 */
unsigned char data_to_send[50]; //用于绘图

/*!
  * @brief    Send_Data函数是协议中所有发送数据功能使用到的发送函数
  * @param    dataToSend   :   要发送的数据首地址
  * @param    length       :   要发送的数据长度
  * @return   无
  * @note     移植时，用户应根据自身应用的情况，根据使用的通信方式，实现此函数
  * @see      内部调用
  */
static void ANO_DT_Send_Data(unsigned char *dataToSend , unsigned short length)
{
    uart_write_buffer(UART_7, dataToSend, length);
}
/*!
  * @brief    Data_sent_imuRAW函数用于传送所有imu原始数据
  * @return   无
  * @note     无
  * @see      略
  */
void Data_sent_imuRAW(int16 acc_x, int16 acc_y, int16 acc_z, int16 gyro_x, int16 gyro_y, int16 gyro_z)
{
    unsigned char  _cnt=0;
    unsigned char i = 0;
    unsigned char sumcheck = 0;
    unsigned char addcheck = 0;

    data_to_send[_cnt++] = 0xAA;      //匿名协议帧头  0xAAAA
    data_to_send[_cnt++] = 0xFF;      //目标地址
    data_to_send[_cnt++] = 0x01;      //imu对应功能码0x01

    data_to_send[_cnt++] = 13;        //数据长度为13

    data_to_send[_cnt++] = BYTE0(acc_x);//对16位的 6个数据进行处理
    data_to_send[_cnt++] = BYTE1(acc_x);
    data_to_send[_cnt++] = BYTE0(acc_y);
    data_to_send[_cnt++] = BYTE1(acc_y);
    data_to_send[_cnt++] = BYTE0(acc_z);
    data_to_send[_cnt++] = BYTE1(acc_z);
    data_to_send[_cnt++] = BYTE0(gyro_x);
    data_to_send[_cnt++] = BYTE1(gyro_x);
    data_to_send[_cnt++] = BYTE0(gyro_y);
    data_to_send[_cnt++] = BYTE1(gyro_y);
    data_to_send[_cnt++] = BYTE0(gyro_z);
    data_to_send[_cnt++] = BYTE1(gyro_z);

    data_to_send[_cnt++] = 1;//SHOCK_STA数据，震动状态，不知道干什么用的

    for(i=0; i < (data_to_send[3]+4); i++) //数据校验
    {
        sumcheck += data_to_send[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
        addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
    };

    data_to_send[_cnt++]=sumcheck;
    data_to_send[_cnt++]=addcheck;

    ANO_DT_Send_Data(data_to_send, _cnt);//数据发送
}

/*!
  * @brief    Data_sent_imuUnit函数用于传送所有imu单位转换后数据
  * @return   无
  * @note     使用时注意用户功能码不要重复
  * @see      略
  */
void Data_sent_imuUnit(float acc_x, float acc_y, float acc_z, float gyro_x, float gyro_y, float gyro_z)
{
    unsigned char  _cnt=0;
    unsigned char i = 0;
    unsigned char sumcheck = 0;
    unsigned char addcheck = 0;

    int16 uax,uay,uaz,ugx,ugy,ugz;

    uax = (int16)(acc_x*1000);
    uay = (int16)(acc_y*1000);
    uaz = (int16)(acc_z*1000);
    ugx = (int16)(gyro_x*1000);
    ugy = (int16)(gyro_y*1000);
    ugz = (int16)(gyro_z*1000);

    data_to_send[_cnt++] = 0xAA;      //匿名协议帧头  0xAAAA
    data_to_send[_cnt++] = 0xFF;      //目标地址
    data_to_send[_cnt++] = 0xFA;      //对应用户功能码0xFF

    data_to_send[_cnt++] = 13;        //数据长度为13

    data_to_send[_cnt++] = BYTE0(uax);//对16位的 6个数据进行处理
    data_to_send[_cnt++] = BYTE1(uax);
    data_to_send[_cnt++] = BYTE0(uay);
    data_to_send[_cnt++] = BYTE1(uay);
    data_to_send[_cnt++] = BYTE0(uaz);
    data_to_send[_cnt++] = BYTE1(uaz);
    data_to_send[_cnt++] = BYTE0(ugx);
    data_to_send[_cnt++] = BYTE1(ugx);
    data_to_send[_cnt++] = BYTE0(ugy);
    data_to_send[_cnt++] = BYTE1(ugy);
    data_to_send[_cnt++] = BYTE0(ugz);
    data_to_send[_cnt++] = BYTE1(ugz);

    data_to_send[_cnt++] = 1;//SHOCK_STA数据，震动状态，不知道干什么用的

    for(i=0; i < (data_to_send[3]+4); i++) //数据校验
    {
        sumcheck += data_to_send[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
        addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
    };

    data_to_send[_cnt++]=sumcheck;
    data_to_send[_cnt++]=addcheck;

    ANO_DT_Send_Data(data_to_send, _cnt);//数据发送
}

/*!
  * @brief    Data_sent_euler发送欧拉角
  * @param    roll    :   翻滚角
  * @param    pitch   :   俯仰角
  * @param    yaw     :   航向角
  * @return   无
  * @note     保留到小数点后两位
  * @see      略
  */
void Data_sent_euler(float roll, float pitch, float yaw)
{
    unsigned char  _cnt=0;
    unsigned char i = 0;
    unsigned char sumcheck = 0;
    unsigned char addcheck = 0;
    int16 p,r,y;
    p = (int16)(pitch * 100);
    r = (int16)(roll * 100);
    y = (int16)(yaw * 100);

    data_to_send[_cnt++] = 0xAA;      //匿名协议帧头  0xAAAA
    data_to_send[_cnt++] = 0xFF;      //目标地址
    data_to_send[_cnt++] = 0x03;      //欧拉角对应功能码0x03

    data_to_send[_cnt++] = 7;        //数据长度为7

    data_to_send[_cnt++] = BYTE0(r);//对16位的 6个数据进行处理
    data_to_send[_cnt++] = BYTE1(r);
    data_to_send[_cnt++] = BYTE0(p);
    data_to_send[_cnt++] = BYTE1(p);
    data_to_send[_cnt++] = BYTE0(y);
    data_to_send[_cnt++] = BYTE1(y);

    data_to_send[_cnt++] = 1;//fusion_sta数据，融合状态，不知道干什么用的

    for(i=0; i < (data_to_send[3]+4); i++) //数据校验
    {
        sumcheck += data_to_send[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
        addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
    };

    data_to_send[_cnt++]=sumcheck;
    data_to_send[_cnt++]=addcheck;

    ANO_DT_Send_Data(data_to_send, _cnt);//数据发送
}


/*!
  * @brief    Data_sent_euler_exp发送目标欧拉角
  * @param    roll    :   翻滚角
  * @param    pitch   :   俯仰角
  * @param    yaw     :   航向角
  * @return   无
  * @note     角度值保留到小数点后两位
  * @see      略
  */
void Data_sent_euler_exp(float exp_roll, float exp_pitch, float exp_yaw)
{
    unsigned char  _cnt=0;
    unsigned char i = 0;
    unsigned char sumcheck = 0;
    unsigned char addcheck = 0;
    int16 p,r,y;
    p = (int16)(exp_pitch * 100);
    r = (int16)(exp_roll * 100);
    y = (int16)(exp_yaw * 100);

    data_to_send[_cnt++] = 0xAA;      //匿名协议帧头  0xAAAA
    data_to_send[_cnt++] = 0xFF;      //目标地址
    data_to_send[_cnt++] = 0x03;      //欧拉角对应功能码0x01

    data_to_send[_cnt++] = 7;        //数据长度为7

    data_to_send[_cnt++] = BYTE0(r);//对16位的 6个数据进行处理
    data_to_send[_cnt++] = BYTE1(r);
    data_to_send[_cnt++] = BYTE0(p);
    data_to_send[_cnt++] = BYTE1(p);
    data_to_send[_cnt++] = BYTE0(y);
    data_to_send[_cnt++] = BYTE1(y);

    data_to_send[_cnt++] = 1;//fusion_sta数据，融合状态，不知道干什么用的

    for(i=0; i < (data_to_send[3]+4); i++) //数据校验
    {
        sumcheck += data_to_send[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
        addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
    };

    data_to_send[_cnt++]=sumcheck;
    data_to_send[_cnt++]=addcheck;

    ANO_DT_Send_Data(data_to_send, _cnt);//数据发送
}

/*!
  * @brief    向上位机发送1组int32数据
  * @param    data1： 发送给上位机显示波形
  * @return   无
  * @note     因为懒得配置不同的数据类型长度，所以说用了最大范围的int32，
  *           请在传入数据前将数据转换为int32，浮点数的使用见下
  * @see
  *     int32 pwm1;     int16 pwm2;
  *     int8  pwm3;     float pwm4;
  *
  *     int32 data[4];//用于传输的数据数组
  *
  *     data[0]=pwm1;
  *     data[1]=(int32)pwm2;
  *     data[2]=(int32)pwm3;
  *     data[3]=(int32)(pwm4*100);//保留两位小数
  *     ANO_DT_send_int32(0xF2, 4, data)//利用用户协议帧0xF1
  */
void ANO_DT_send_int32(uint8 user_ad, uint8 len, int32 *data)
{
    unsigned char  _cnt=0;
    unsigned char i = 0;
    unsigned char sumcheck = 0;
    unsigned char addcheck = 0;
    int32 temp;//用于暂存数据

    data_to_send[_cnt++] = 0xAA;      //匿名协议帧头  0xAAAA
    data_to_send[_cnt++] = 0xFF;
    data_to_send[_cnt++] = user_ad;      //使用用户协议帧user_ad

    data_to_send[_cnt++] = len*4;        //1个int32_t  长度4个字节

    for(i = 0; i<len;i++)
    {
        temp = *(data+i);
        data_to_send[_cnt++]=BYTE0(temp);
        data_to_send[_cnt++]=BYTE1(temp);
        data_to_send[_cnt++]=BYTE2(temp);
        data_to_send[_cnt++]=BYTE3(temp);
    }//int32处理为4个8位数据
    for(i=0; i < (data_to_send[3]+4); i++) //数据校验
    {
        sumcheck += data_to_send[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
        addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
    };

        data_to_send[_cnt++]=sumcheck;
        data_to_send[_cnt++]=addcheck;
        ANO_DT_Send_Data(data_to_send, _cnt);
}
//
/*!
  * @brief    ANO波形同步刷新函数
  * @param    无
  * @return   无
  * @note     如果期望波形刷新没有填充数据，则将其放置每一次全部波形祯发送之后
  *           如果只用到一个数据祯则无所谓，多个其实除非是特殊情况也可以无视这个东西
  * @see      略
  */
void ANO_vsync(void)
{
    unsigned char  _cnt=0;
    unsigned char i = 0;
    unsigned char sumcheck = 0;
    unsigned char addcheck = 0;

    data_to_send[_cnt++] = 0xAA;      //匿名协议帧头  0xAAAA
    data_to_send[_cnt++] = 0xFF;
    data_to_send[_cnt++] = 0xFB;      //使用波形同步刷新协议帧0xFB

    data_to_send[_cnt++] = 2;         //数据长度为0

    for(i=0; i < (data_to_send[3]+4); i++) //数据校验
    {
        sumcheck += data_to_send[i]; //从帧头开始，对每一字节进行求和，直到DATA区结束
        addcheck += sumcheck; //每一字节的求和操作，进行一次sumcheck的累加
    };

        data_to_send[_cnt++]=sumcheck;
        data_to_send[_cnt++]=addcheck;
        ANO_DT_Send_Data(data_to_send, _cnt);
}
