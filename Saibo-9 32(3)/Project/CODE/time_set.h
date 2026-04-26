#ifndef _TIME_SET_H_
#define _TIME_SET_H_
typedef struct
{
	unsigned short int cnt_1ms;
	unsigned short int cnt_2ms;
	unsigned short int cnt_5ms;
	unsigned short int cnt_10ms;
	unsigned short int cnt_20ms;
	unsigned short int cnt_50ms;
	
	unsigned char check_flag;
}LoopTypedef;

extern LoopTypedef   Loop;
extern unsigned char init_cnt; //任务调度开关

void Loop_Check(void);
void duty_Loop(void);
void duty1_Loop(void);

void duty_1ms(void);
void duty_2ms(void);
void duty_5ms(void);
void duty_10ms(void);
void duty_20ms(void);
void duty_50ms(void);
void duty1_1ms(void);
void duty1_2ms(void);
void duty1_5ms(void);
void duty1_10ms(void);
void duty1_20ms(void);
void duty1_50ms(void);

void state_analyze(void);
/*外部变量的声明*/

extern LoopTypedef Loop;

extern unsigned char init_cnt; //任务调度开关
extern float speed_L,speed_R;
extern int moto;
extern float y_angle;
extern float chuku_flag;
extern int zhijiaowan;
#endif
