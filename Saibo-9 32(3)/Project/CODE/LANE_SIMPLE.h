#ifndef _LANE_SIMPLE_H_
#define _LANE_SIMPLE_H_

#define wandao_IN    84
#define lianxuwandao_IN    85
#define shizi_IN    86      

void wandao_do(void);
void lianxuwandao_do(void);
void shizi_do(void);
void wandao_Fsm(void);
void shizi_Fsm(void);
void lianxuwandao_Fsm(void);
void podao_Fsm(void);

typedef struct
{
 
 int wandao_flag;  //»Î±Í÷æ
 
 int wandao_out_flag; 
}_WANDAOVAR_;
extern float last_lenth;
extern _WANDAOVAR_ wandaoVar;
extern int wandao_flag;
#endif