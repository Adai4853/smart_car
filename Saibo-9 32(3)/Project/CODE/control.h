#ifndef control_h
#define control_h

extern float last_wrong1,SANCHAlast_wrong1;
extern int yuanhuan_Flag1,yuanhuan_Flag2,yuanhuan_Flag3,yuanhuan_Flag4;
extern int zuohuan,youhuan;
extern int zuoku,youku,ku;
extern double KP;
extern double KD;
extern double KI;
extern ruku_flag;
void huandao_judge(void);
void Huandao_Fsm(void);
void ruku_Fsm(void);
#endif