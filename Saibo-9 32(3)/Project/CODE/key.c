#include "key.h"
#include "board.h"
#include "common.h"
#include "headfile.h"

/********按键部分********/

KeyMessageNode KeyMessage =
{
	0,
	0,
	0,
	0,
};

//简单延时
static void KeyDelay(unsigned int time)
{
	while(--time);
}

void KeyInit(void)
{
	gpio_mode(P6_7,GPI_IMPEDANCE);
  gpio_mode(P5_1,GPI_IMPEDANCE);
  gpio_mode(P6_6,GPI_IMPEDANCE);
  gpio_mode(P3_2,GPI_IMPEDANCE);
	gpio_mode(P5_0,GPI_IMPEDANCE);
	gpio_mode(P6_0,GPI_IMPEDANCE);
	gpio_mode(P6_1,GPI_IMPEDANCE);
	
	gpio_pull_set(P6_7,PULLUP);
	gpio_pull_set(P5_1,PULLUP);
	gpio_pull_set(P6_6,PULLUP);
	gpio_pull_set(P3_2,PULLUP);
	gpio_pull_set(P5_0,PULLUP);
	gpio_pull_set(P5_0,PULLUP);
	gpio_pull_set(P6_1,PULLUP);
}

//按键长按检测
//需要用于定时器中断当中
void KeyContinuousCheck(void)
{
	if(KeyMessage.long_press_check == 1)	//开始按键长按检测
	{
		++KeyMessage.long_press_time;
	}
	else
	{
		KeyMessage.long_press_time = 0;
	}
	
	if(KeyMessage.long_press_time == 50)	//已经按下了x的时间
	{
		KeyMessage.long_press_time = 0;
		KeyMessage.long_press_mode = 1;
	}
}

//按键扫描
KeyModeNode KeyScan(void)
{
    static unsigned char key_scan_flag = 1; //按键扫描标志

    if(KeyMessage.long_press_mode == 1)
    {
        key_scan_flag = 1;
    }

    if(key_scan_flag &&(KEY1==0 || KEY2==0 || KEY3==0 || KEY4==0 || KEY5==0|| KEY6==0))
    {
        KeyDelay(50);   //消除抖动
        key_scan_flag = 0;  //按键扫描关闭
        //限制特定的按键才能启动长按功能
        if(KEY1==0 || KEY2==0 || KEY3==0 || KEY4==0 || KEY5==0)
        {
            KeyMessage.long_press_check = 1;    //启动按键长按检测
        }
        if(KeyMessage.long_press_mode == 1)
        {
            KeyDelay(60000);   //防止长按时数据变化太快
        }

        //按键返回键值
        if(KEY5==0)            return KEY_DIRECTION_UP;
        else if(KEY2==0)       return KEY_START;
        else if(KEY3==0)       return KEY_DIRECTION_DOWN;
        else if(KEY4==0)       return KEY_DECREASE;
        else if(KEY1==0)       return KEY_ADD;
//        else if(KEY6==0)       return Car_GO;
    }
    else if(KEY1==1&&KEY2==1&&KEY3==1&&KEY4==1&&KEY5==1)
    {
        key_scan_flag = 1;
        KeyMessage.long_press_check = 0;    //关闭按键长按检测
        KeyMessage.long_press_mode = 0;     //关闭按键长按模式
    }
    return KEY_NULL;
}

//调试函数
//Regulated_quantity:被调量
//number：调节量
void DebugC(char *Regulated_quantity,char number)
{
    if(KeyMessage.KeyValue==KEY_ADD)
      *Regulated_quantity+=number;
    if(KeyMessage.KeyValue==KEY_DECREASE)
      *Regulated_quantity-=number;
}

void DebugI(int *Regulated_quantity,int number)
{
    if(KeyMessage.KeyValue==KEY_ADD)
      *Regulated_quantity+=number;
    if(KeyMessage.KeyValue==KEY_DECREASE)
      *Regulated_quantity-=number;
}

void DebugD(double *Regulated_quantity,double number)
{
    if(KeyMessage.KeyValue==KEY_ADD)
      *Regulated_quantity+=number;
    if(KeyMessage.KeyValue==KEY_DECREASE)
      *Regulated_quantity-=number;
}

void DebugF(float *Regulated_quantity,float number)
{
    if(KeyMessage.KeyValue==KEY_ADD)
      *Regulated_quantity+=number;
    if(KeyMessage.KeyValue==KEY_DECREASE)
      *Regulated_quantity-=number;
}


/********拨码开关部分********/

struct SwitchMessageNode SwitchMessage;


SwitchModeNode SwitchScan(void)
{
     static unsigned char swtich_scan_flag = 1;
     if(swtich_scan_flag &&(SWITCH1==0 || SWITCH2==0))
     {
          if(SWITCH1==0)       return  SWITCH1_ON;
          else if(SWITCH2==0)  return  SWITCH2_ON;


     }
          return SWITCH_NULL;
}


