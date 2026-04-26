#ifndef _DISPLAY_H
#define _DISPLAY_H

#include "common.h"

// PAGE && LINE
#define LAST_PAGE PAGE8
#define FIRST_PAGE PAGE1
#define LAST_SPAGE S_PAGE3
#define FIRST_SAGE S_PAGE1
#define LAST_LINE LINE8
#define FIRST_LINE LINE0

#define PAGE_NUM_X  160
#define PAGE_NUM_Y  128


//菜单显示状态
typedef enum
{
    INFO_START = 0,
    INFO_IMAGE,
    INFO_PID,
}MenuStatusNode;

//switch关闭时页显示状态
typedef enum
{
    PAGE1 = 1,
    PAGE2,
	  PAGE3,
	  PAGE4,
	  PAGE5,
	  PAGE6,
	  PAGE7,
	  PAGE8,
}PageStatusNode;

//switch开启时页显示状态
typedef enum
{
    S_PAGE1 = 1,
    S_PAGE2,
    S_PAGE3,
    S_PAGE4,
    S_PAGE5,
    S_PAGE6,

}SPageStatusNode;

//行显示状态
typedef enum
{
	  LINE0 = 1,
    LINE1,
    LINE2,
    LINE3,
    LINE4,
    LINE5,
    LINE6,
    LINE7,
    LINE8,
}LineStatusNode;

//显示界面配置结构体
//定义显示的菜单，行数
struct DataShowFunctionNode
{
    PageStatusNode  PageStatus;     //Switch关闭时页状态
    SPageStatusNode SPageStatus;    //Switch开启时页状态
//    MenuStatusNode  MenuStatus;     //功能能选择，暂时无用
    LineStatusNode  LineStatus;     //行显示状态
};
extern struct DataShowFunctionNode DataShowFunction;


/*函数的声明*/
extern void AppDataShowFunction(void);//用户界面(LCD)
#endif