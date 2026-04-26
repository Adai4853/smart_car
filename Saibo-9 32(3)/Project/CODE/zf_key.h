#ifndef key_h
#define key_h


//定义开关引脚
#define KEY1        P37
#define KEY2        P35
#define KEY3        P71
#define KEY4        P41
#define KEY5        P16

//定义按键状态
#define KEY_ON		0	//按键按下
#define KEY_OFF		1	//按键松开

//开关功能
typedef enum
{
	KEY_NULL = 0,     	//无按键按下
	KEY_START,	          //菜单键 1
	KEY_DIRECTION_UP, //方向上键 2
	KEY_ADD,            //加 3
	KEY_DECREASE,       //减 4
}KeyModeNode;

//按键结构体
struct KeyMessageNode 
{
	unsigned char long_press_mode;	//按键长按模式启动,1为长按启动，0为长按关闭
	unsigned char long_press_check;	//按键长按检查
	unsigned char long_press_time;	//按键长按检测时间
	
	KeyModeNode KeyValue;
};

extern struct KeyMessageNode KeyMessage;

void KeyContinuousCheck(void);	//按键长按检测
KeyModeNode KeyScan(void);	//按键扫描
void DebugC(char *Regulated_quantity,char number);
void DebugI(int *Regulated_quantity,int number);
void DebugD(double *Regulated_quantity,double number);
void DebugF(float *Regulated_quantity,float number);
void KeyInit(void);
void Key_Switch();

////定义拨码开关引脚
#define SWITCH1             P13
#define SWITCH2             P15
#define SWITCH3             P47
#define SWITCH4             P63
#define SWITCH5             P61
#define SWITCH6             P07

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

