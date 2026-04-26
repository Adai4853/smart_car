#ifndef key_h
#define key_h


//定义开关引脚
#define KEY1        P67
#define KEY2        P51
#define KEY3        P66
#define KEY4        P32
#define KEY5        P50
#define KEY6        P60
#define KEY7        P61


//定义按键状态
#define KEY_ON		0	//按键按下
#define KEY_OFF		1	//按键松开

//开关功能
typedef enum
{
	KEY_NULL = 0,     	//无按键按下
	KEY_START,	        //页面下键
//  KEY_MENU,	          //页面上键 
	KEY_DIRECTION_UP,   //方向上键
	KEY_DIRECTION_DOWN, //方向下键
	KEY_ADD,            //加
	KEY_DECREASE,       //减
}KeyModeNode;

//按键结构体
typedef struct  
{
	unsigned char long_press_mode;	//按键长按模式启动,1为长按启动，0为长按关闭
	unsigned char long_press_check;	//按键长按检查
	unsigned char long_press_time;	//按键长按检测时间
	
	KeyModeNode KeyValue;
}KeyMessageNode;

extern KeyMessageNode KeyMessage;
void KeyInit(void);
void KeyContinuousCheck(void);	//按键长按检测
KeyModeNode KeyScan(void);	//按键扫描
void DebugC(char *Regulated_quantity,char number);
void DebugI(int *Regulated_quantity,int number);
void DebugD(double *Regulated_quantity,double number);
void DebugF(float *Regulated_quantity,float number);


////定义拨码开关引脚
#define SWITCH1             P64
#define SWITCH2             P65
#define SWITCH3             P40
#define SWITCH4             P47
#define SWITCH5             P62
#define SWITCH6             P63

//定义拨码开关状态
#define SWITCH_OFF		1	//开关关闭
#define SWITCH_ON		0  	//开关打开

//拨码开关功能
typedef enum
{  
      SWITCH_NULL = 0,  //无拨码开关打开
      SWITCH1_ON,
      SWITCH2_ON,
	    SWITCH3_ON,
	    SWITCH4_ON,
	    SWITCH5_ON,
	    SWITCH6_ON,
}SwitchModeNode;

struct SwitchMessageNode
{
      unsigned char LastSwitch;
      SwitchModeNode SwitchValue;
};

extern struct SwitchMessageNode SwitchMessage;

SwitchModeNode SwitchScan(void);//拨码开关按键扫描 
#endif
