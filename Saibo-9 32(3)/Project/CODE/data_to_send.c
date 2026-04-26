#include "data_to_send.h"

#define BYTE0(TEMP)     (*(char*)(&TEMP))      //数据切割
#define BYTE1(TEMP)     (*((char*)(&TEMP)+1))
#define BYTE2(TEMP)     (*((char*)(&TEMP)+2))
#define BYTE3(TEMP)     (*((char*)(&TEMP)+3))
	
	uint8 DataToSend[60];
  
  extern float x;
void ANOTC_Send1()
{
		  uint8 _cnt = 0;
		uint8 sc = 0;//数据校验
    uint8 ac = 0;
    
    DataToSend[_cnt++] =  0xAA;
    DataToSend[_cnt++] =  0xFF;
    DataToSend[_cnt++] =  0xF1;
    DataToSend[_cnt++] =  4;
	  DataToSend[_cnt++] =  1;//数据填充
    DataToSend[_cnt++] =  2;
    DataToSend[_cnt++] =  3;
    DataToSend[_cnt++] =  4;
	  
    for(x=0;x<DataToSend[3]+4;x++)
    {
    sc += DataToSend[x];
    ac += sc;
    }
    DataToSend[_cnt++] = sc;
    DataToSend[_cnt++] = ac;
		
		for(x = 0;x<_cnt;x++)
    {
			uart_putchar(DEBUG_UART,DataToSend[x]);
    }
}

	void ANOTC_Send(int16 stara,int16 sreal)
{
	  uint8 _cnt = 0;
		uint8 sc = 0;//数据校验
    uint8 ac = 0;
    
    DataToSend[_cnt++] =  0xAA;
    DataToSend[_cnt++] =  0xFF;
    DataToSend[_cnt++] =  0xF1;
    DataToSend[_cnt++] =  4;
	
	  DataToSend[_cnt++] =  BYTE1(stara);//数据填充
    DataToSend[_cnt++] =  BYTE0(stara);

    DataToSend[_cnt++] =  BYTE1(sreal);
    DataToSend[_cnt++] =  BYTE0(sreal);
	

	  
    for(x=0;x<DataToSend[3]+4;x++)
    {
    sc += DataToSend[x];
    ac += sc;
    }
    DataToSend[_cnt++] = sc;
    DataToSend[_cnt++] = ac;
		
		for(x = 0;x<_cnt;x++)
    {
        uart_putchar(DEBUG_UART,DataToSend[x]);
    }
}

void ANOTC_Send2(int16 stara,int16 sreal,int16 sleal,int16 syeal)
{
	  uint8 _cnt = 0;
		uint8 sc = 0;//数据校验
    uint8 ac = 0;
    
    DataToSend[_cnt++] =  0xAA;
    DataToSend[_cnt++] =  0xFF;
    DataToSend[_cnt++] =  0xF1;
    DataToSend[_cnt++] =  8;
	
	  DataToSend[_cnt++] =  BYTE1(stara);//数据填充
    DataToSend[_cnt++] =  BYTE0(stara);

    DataToSend[_cnt++] =  BYTE1(sreal);
    DataToSend[_cnt++] =  BYTE0(sreal);
	
    DataToSend[_cnt++] =  BYTE1(sleal);
    DataToSend[_cnt++] =  BYTE0(sleal);
	
 	  DataToSend[_cnt++] =  BYTE1(syeal);
    DataToSend[_cnt++] =  BYTE0(syeal);
	  
    for(x=0;x<DataToSend[3]+4;x++)
    {
    sc += DataToSend[x];
    ac += sc;
    }
    DataToSend[_cnt++] = sc;
    DataToSend[_cnt++] = ac;
		
		for(x = 0;x<_cnt;x++)
    {
        uart_putchar(DEBUG_UART,DataToSend[x]);
    }
}

void ANOTC_Send_int16(uint8 user_ad,uint8 len,int16 *datarx)
{
	  uint8 _cnt = 0;
		uint8 sc = 0;//数据校验
    uint8 ac = 0;
    
    DataToSend[_cnt++] =  0xAA;
    DataToSend[_cnt++] =  0xFF;
    DataToSend[_cnt++] =  user_ad;
    DataToSend[_cnt++] =  len*2;

    for(i = 0; i<len;i++)
    {
        temp = *(datarx+i);
        DataToSend[_cnt++]=BYTE1(temp);
        DataToSend[_cnt++]=BYTE0(temp);
    }//int32处理为4个8位数据
	  
    for(x=0;x<DataToSend[3]+4;x++)
    {
    sc += DataToSend[x];
    ac += sc;
    }
    DataToSend[_cnt++] = sc;
    DataToSend[_cnt++] = ac;
		
		for(x = 0;x<_cnt;x++)
    {
        uart_putchar(DEBUG_UART,DataToSend[x]);
    }
}

void ANOTC_Send_int162(uint8 user_ad,uint8 len,int16 *datarx)
{
	  uint8 _cnt = 0;
		uint8 sc = 0;//数据校验
    uint8 ac = 0;
    
    DataToSend[_cnt++] =  0xAA;
    DataToSend[_cnt++] =  0xFF;
    DataToSend[_cnt++] =  user_ad;
    DataToSend[_cnt++] =  len*2;

    for(i = 0; i<len;i++)
    {
        temp = *(datarx+i);
        DataToSend[_cnt++]=BYTE1(temp);
        DataToSend[_cnt++]=BYTE0(temp);
    }//int32处理为4个8位数据
	  
    for(x=0;x<DataToSend[3]+4;x++)
    {
    sc += DataToSend[x];
    ac += sc;
    }
    DataToSend[_cnt++] = sc;
    DataToSend[_cnt++] = ac;
		
		for(x = 0;x<_cnt;x++)
    {
        uart_putchar(DEBUG_UART,DataToSend[x]);
    }
}

void ANOTC_Send4(int16 stara,int16 sreal,int16 sleal,int16 syeal,int16 ubk1,int16 ubk2,int16 ubk3,int16 ubk4)
{
	  uint8 _cnt = 0;
		uint8 sc = 0;//数据校验
    uint8 ac = 0;
    
    DataToSend[_cnt++] =  0xAA;
    DataToSend[_cnt++] =  0xFF;
    DataToSend[_cnt++] =  0xF1;
    DataToSend[_cnt++] =  16;
	
	  DataToSend[_cnt++] =  BYTE1(stara);//数据填充
    DataToSend[_cnt++] =  BYTE0(stara);

    DataToSend[_cnt++] =  BYTE1(sreal);
    DataToSend[_cnt++] =  BYTE0(sreal);
	
    DataToSend[_cnt++] =  BYTE1(sleal);
    DataToSend[_cnt++] =  BYTE0(sleal);
	
 	  DataToSend[_cnt++] =  BYTE1(syeal);
    DataToSend[_cnt++] =  BYTE0(syeal);
	  
		DataToSend[_cnt++] =  BYTE1(ubk1);//数据填充
    DataToSend[_cnt++] =  BYTE0(ubk1);

    DataToSend[_cnt++] =  BYTE1(ubk2);
    DataToSend[_cnt++] =  BYTE0(ubk2);
	
    DataToSend[_cnt++] =  BYTE1(ubk3);
    DataToSend[_cnt++] =  BYTE0(ubk3);
	
 	  DataToSend[_cnt++] =  BYTE1(ubk4);
    DataToSend[_cnt++] =  BYTE0(ubk4);
		
    for(x=0;x<DataToSend[3]+4;x++)
    {
    sc += DataToSend[x];
    ac += sc;
    }
    DataToSend[_cnt++] = sc;
    DataToSend[_cnt++] = ac;
		
		for(x = 0;x<_cnt;x++)
    {
        uart_putchar(DEBUG_UART,DataToSend[x]);
    }
}