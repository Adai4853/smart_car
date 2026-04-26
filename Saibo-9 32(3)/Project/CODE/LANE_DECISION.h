#ifndef _LANE_DECISION_H_
#define _LANE_DECISION_H_

void zhidao_do(void);
void Sancha_Fsm(void);
void huandao_Fsm(void);
int SanchaQuantitySurplus(void);
void huandao_do_in(void);
void huandao_do_out(void);
void huandao_do_inside(void);
void chuku_Fsm(void);
//道路类型
#define SANCHA_IN       71
#define SANCHA__INSIDE   72
#define SANCHA__OUT      73
#define HUANDAO_IN      80
#define HUANDAO_INSIDE 82
#define HUANDAO_OUT    83
#define CHUKU_BEGIN   90
#define CHUKU_END   92

//三岔条件
#define SANCHA_CONDITION_L_1 (ADC[0]<=29 && ADC[0]>=1)
#define SANCHA_CONDITION_L_2 (ADC[1]<=89 && ADC[1]>=23)
#define SANCHA_CONDITION_L_3 (ADC[2]<=72 && ADC[2]>=16)
#define SANCHA_CONDITION_L_4 (ADC[3]<=81 && ADC[3]>=14)
#define SANCHA_CONDITION_L_5 (ADC[4]<=22 && ADC[4]>=1)
#define SANCHA_CONDITION_L_6 (ADC[6]<=30 && ADC[6]>=1)
#define SANCHA_CONDITION_L_7 (ADC[1]>=ADC[0] && ADC[1]>=ADC[2])
#define SANCHA_CONDITION_L_8 (ADC[3]>=ADC[4] && ADC[3]>=ADC[2])
//#define SANCHA_CONDITION_L_9 (ADC[1]>=ADC[0] && ADC[1]>=ADC[2])
//#define SANCHA_CONDITION_L_10 
//十字结构体
typedef struct
{
  //默认属性
  int quantity;      //数量
int sancha_flag;  //入标志
  //特有属性

}_SANCHAVAR_;

typedef struct
{
 
 int huandao_flag;  //入标志

 int huandao_out_flag; 
}_HUANDAOVAR_;
typedef enum
{
  zhidao,        //正常路径
  sancha,	//三叉
  huandao,     //环岛
	wandao,
	lianxuwandao,
	shizi,
	chuku,
	ruku,
	podao,
}MainStatusNode;

extern float aderror_curr, last_err,ad_curr,adsum_error,adc_error_last;
extern float last_lenthL;
extern _SANCHAVAR_ SanchaVar;
extern _HUANDAOVAR_ huandaovar;
#endif