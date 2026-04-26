#include "headfile.h"

extern PosiPidNode mpid;
extern PosiPidNode epid;
extern InrcPidNode slpid;
extern InrcPidNode srpid;
extern  float motospeed;
extern float pcontrol;
extern float kp_w; 
extern int AD_G_Left,AD_G_LeftM,AD_G_Middle,AD_G_RightM,AD_G_Right;
struct DataShowFunctionNode DataShowFunction ;
extern MainStatusNode MainStatus;
void LCD_UI_PageSelect(void)
{
	SwitchMessage.SwitchValue = SwitchScan(); //获取拨码开关值
	if (SwitchMessage.LastSwitch != SwitchMessage.SwitchValue)
		   lcd_clear(BLACK); //如果和上一个不一样，即Switch更换，则清屏一次
	SwitchMessage.LastSwitch = SwitchMessage.SwitchValue;
	KeyMessage.KeyValue = KeyScan();
	switch (SwitchMessage.SwitchValue)
	{
	case SWITCH_NULL: //当无switch打开时
	{
		
		switch (KeyMessage.KeyValue)
		{
		case KEY_START:
		{
			DataShowFunction.PageStatus += 1;
			if (DataShowFunction.PageStatus > LAST_PAGE)
				DataShowFunction.PageStatus = FIRST_PAGE;
			lcd_clear(BLACK);
		}
		break;

		case KEY_DIRECTION_UP:
		{
			DataShowFunction.LineStatus += 1;
			if (DataShowFunction.LineStatus > LAST_LINE)
				DataShowFunction.LineStatus = FIRST_LINE;
			lcd_clear(BLACK);
		}
		break;
		
	  case KEY_DIRECTION_DOWN:
		{
			DataShowFunction.LineStatus -= 1;
			if (DataShowFunction.LineStatus < FIRST_LINE)
				DataShowFunction.LineStatus = LAST_LINE;
			lcd_clear(BLACK);
		}
		break;
		
  default:break;
	}
}break;
	
	case SWITCH1_ON: //当switch打开时
	{
		
		switch (KeyMessage.KeyValue)
		{
		case KEY_START:
		{
			DataShowFunction.PageStatus += 1;
			if (DataShowFunction.PageStatus > LAST_PAGE)
				DataShowFunction.PageStatus = FIRST_PAGE;
			lcd_clear(BLACK);
		}
		break;

		case KEY_DIRECTION_UP:
		{
			DataShowFunction.LineStatus += 1;
			if (DataShowFunction.LineStatus > LAST_LINE)
				DataShowFunction.LineStatus = FIRST_LINE;
			lcd_clear(BLACK);
		}
		break;

				case KEY_DIRECTION_DOWN:
		{
			DataShowFunction.LineStatus -= 1;
			if (DataShowFunction.LineStatus < FIRST_LINE)
				DataShowFunction.LineStatus = LAST_LINE;
			lcd_clear(BLACK);
		}
		break;
		
	break;
  default:break;
	}
}break;
//	case SWITCH1_ON: //switch打开时
//	{
//		DataShowFunction.PageStatus += 1;
//		break;
//	}
}
}
void LCD_UI_Debug(int page, int choose)
{
	switch (SwitchMessage.SwitchValue)
	{        
	case SWITCH_NULL:
	{
		switch (page)
		{
		case 1://page1
		 {
			switch (choose)
			{
			case 1:
				break;
      case 2:
				break;
			case 3:
				break;
			case 4:
				break;
			default:break;
			}
		 }
		break;
		case 2://page2
		 {
			switch (choose)
			{
			case 1:
				DebugF(&epid.kp, 0.05);
				break;
			case 2:
				DebugF(&epid.ki, 0.01);
				break;
			case 3:
        DebugF(&epid.kd, 5);
				break;
      case 4:
				DebugF(&pcontrol, 0.1);
				break;     
			case 5:
				
				break;
			case 6:
				DebugF(&mpid.kp, 0.02);
				break;
			case 7:
				DebugF(&mpid.ki, 0.01);
				break;
			case 8:
				DebugF(&mpid.kd, 0.5);
			  break;
			default:break;
			}
		 }break;
		 case 3://page3
		 {
			switch (choose)
			{
				case 3:
				
				break;
			case 2:
				
				break;
			case 1:
				DebugF(&motospeed,5);
			  break;
			default:break;
			}
   	}
		 break;
		case 4://page3
		 {
			switch (choose)
			{
				case 1:
				DebugF(&kp_w,0.01);
				break;
			case 2:
				
				break;
			case 8:
				
			  break;
			default:break;
			}
   	}break;
    }
   } break;
	
	 case SWITCH1_ON:
	{
//		switch (page)
//		{
//case 1://page1
//		 {
			switch (choose)
			{
			case 1:
				break;
      case 2:
				break;
			case 3:
				break;
			case 4:
				DebugF(&srpid.ki, 5);
				break;
			case 5:
				DebugF(&slpid.ki, 5);
				break;
			case 6:
				DebugF(&srpid.kp, 5);
				break;
			case 7:
				DebugF(&slpid.kp, 5);
				break;
			case 8:
				DebugF(&motospeed, 15);
				break;
			default:break;
			}
//		 }
//		break;
//	  }
	 }break;
	default:break;
	}
}

void LCD_UI_Shader(void)
{
	switch (SwitchMessage.SwitchValue)
	{
	   	 case SWITCH_NULL:
	   {
		  switch (DataShowFunction.PageStatus)
		   {
	 	    case PAGE1: 
		    {
           lcd_showstr(PAGE_NUM_X-11,PAGE_NUM_Y, "P1");
					 lcd_showstr(0,0,"adc1");       lcd_showuint16(8*8,0,DataShow.left1);
		    	 lcd_showstr(0,1,"adc2");       lcd_showuint16(8*8,1,DataShow.LM1);
					 lcd_showstr(0,2,"adc3");       lcd_showuint16(8*8,2,DataShow.middle1);
		    	 lcd_showstr(0,3,"adc4");       lcd_showuint16(8*8,3,DataShow.RM1);
           lcd_showstr(0,4,"adc5");       lcd_showuint16(8*8,4,DataShow.Right1);
					
					 lcd_showstr(0,5,"ROAD");     lcd_showint32(8*8,5,MainStatus,5);
					
					 lcd_showstr(0,6,"ADCL2");       lcd_showuint16(8*8,6,DataShow.left2);
		    	 lcd_showstr(0,7,"ADCM2");       lcd_showuint16(8*8,7,DataShow.middle2);
					 lcd_showstr(0,8,"ADCR2");       lcd_showuint16(8*8,8,DataShow.right2);
				
               lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
		    case PAGE2: 
		    {
           lcd_showstr(PAGE_NUM_X-11,PAGE_NUM_Y , "P2");
		    	 lcd_showstr(0,0,"kp");       lcd_showfloat (8*8,0,100*epid.kp,4,2);
		    	 lcd_showstr(0,1,"ki");        lcd_showfloat(8*8,1,epid.ki,4,2);
		    	 lcd_showstr(0,2,"kd");        lcd_showfloat(8*8,2,epid.kd,4,2);		
		       lcd_showstr(0,3,"pcontrol");     lcd_showfloat(8*8,3,pcontrol,4,2);

           

					lcd_showstr(0,5,"kmp");        lcd_showfloat(8*8,5,mpid.kp,4,2);
		    	 lcd_showstr(0,6,"kmi");        lcd_showfloat(8*8,6,mpid.ki,4,2);
		    	 lcd_showstr(0,7,"kmd");        lcd_showfloat(8*8,7,mpid.kd,4,2);							
          lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				case PAGE3: 
		    {
           lcd_showstr(PAGE_NUM_X-11,PAGE_NUM_Y , "P2");
		    	 lcd_showstr(0,0,"error1");        lcd_showfloat(8*8,0,error1,4,2);	
					 lcd_showstr(0,1,"error2");        lcd_showfloat(8*8,1,error2,4,2);			
		       lcd_showstr(0,2,"Now_VL");        lcd_showfloat(8*8,2,Now_V.left,4,2);
           lcd_showstr(0,3,"Now_VR");        lcd_showfloat(8*8,3,Now_V.right,4,2);
					 lcd_showstr(0,4,"Exp.l");         lcd_showfloat(8*8,4,Exp_V.left,4,2);
					 lcd_showstr(0,5,"Exp.r");    lcd_showfloat(8*8,5,Exp_V.right,4,2);
					 lcd_showstr(0,6,"motor");     lcd_showint32(8*8,6,moto,5);
					 lcd_showstr(0,7,"motor");     lcd_showint32(8*8,7,motospeed,5);

					 lcd_showstr(0,8,"len.r");     lcd_showfloat(8*8,8,EncoderData.rightLength,4,2);
					
		    	 lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
	    
				case PAGE4: 
		    {
					lcd_showstr_simspi(PAGE_NUM_X-11,PAGE_NUM_Y , "P4");
           lcd_showstr(0,1,"ADC1");       lcd_showuint16(8*8,1,AD_G_Left);
		    	 lcd_showstr(0,2,"ADC2");       lcd_showuint16(8*8,2,AD_G_LeftM);
					 lcd_showstr(0,3,"ADC3");       lcd_showuint16(8*8,3,AD_G_Middle);
		    	 lcd_showstr(0,4,"ADC4");       lcd_showuint16(8*8,4,AD_G_RightM);
           lcd_showstr(0,5,"ADC5");       lcd_showuint16(8*8,5,AD_G_Right);
					
           lcd_showstr(0,0,"kp_w");       lcd_showfloat(8*8,0,kp_w,4,2);
					lcd_showstr(0,6,"k_row");       lcd_showfloat(8*8,6,k_row,4,2);
					lcd_showstr(0,7,"k_xie");       lcd_showfloat(8*8,7,k_xie,4,2);
					lcd_showstr(0,8,"err0r2");       lcd_showfloat(8*8,8,error2,4,2);
               lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				
								case PAGE5: 
		    {
					lcd_showstr_simspi(PAGE_NUM_X-11,PAGE_NUM_Y , "P5");
//           lcd_showstr(0,1,"ADCL2");       lcd_showuint16(8*8,1,DataShow.left2);
//		    	 lcd_showstr(0,2,"ADCM2");       lcd_showuint16(8*8,2,DataShow.middle2);
//					 lcd_showstr(0,3,"ADCR2");       lcd_showuint16(8*8,3,DataShow.right2);
					 lcd_showstr(0,0,"SAN_V");       lcd_showfloat(8*8,0,SanchaVar.quantity,4,2);
					 lcd_showstr(0,1,"SAN_F");       lcd_showfloat(8*8,1,SanchaVar.sancha_flag,4,2);
		    	 lcd_showstr(0,4,"curr1");       lcd_showfloat(8*8,4,wrong1,4,2);
					 lcd_showstr(0,5,"curr4");       lcd_showfloat(8*8,5,wrong4,4,2);
					lcd_showstr(0,6,"F_sancha");  lcd_showfloat(8*8,6,key_sancha,4,2);
					 lcd_showstr(0,7,"hd_in");  lcd_showfloat(8*8,7,huandao_in_flag,4,2);
					 lcd_showstr(0,8,"hd_F");  lcd_showfloat(8*8,8,huandaovar.huandao_flag,4,2);
               lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
	    }
	   }break;
		 
		 case SWITCH1_ON:
	   {
		  switch (DataShowFunction.PageStatus)
		   {
	 	    case PAGE1: 
		    {
           lcd_showstr(PAGE_NUM_X-11,PAGE_NUM_Y, "P1");
           lcd_showstr(0,1,"Now_VL");    lcd_showfloat(8*8,1,Now_V.left,4,2);
           lcd_showstr(0,2,"Now_VR");    lcd_showfloat(8*8,2,Now_V.right,4,2);
				   lcd_showstr(0,3,"ki_r");    lcd_showfloat(8*8,3,srpid.ki,4,2);
           lcd_showstr(0,4,"ki_l");    lcd_showfloat(8*8,4,slpid.ki,4,2);
				 	 lcd_showstr(0,5,"kp_r");    lcd_showfloat(8*8,5,srpid.kp,4,2);
           lcd_showstr(0,6,"kp_l");    lcd_showfloat(8*8,6,slpid.kp,4,2);
					 lcd_showstr(0,7,"moto");    lcd_showfloat(8*8,7,motospeed,4,2);			
               lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
			}
				
	    }break;
		 
		 case SWITCH2_ON:
	   {
//		  lcd_clear_simspi(BLACK);
	    }break;
	}
}




//用户界面(OLED)
void LCD_UI(void)
{
	LCD_UI_PageSelect(); //选择页面
	LCD_UI_Debug(DataShowFunction.PageStatus, DataShowFunction.LineStatus); //参数修改，仅在switch全部关闭时有效
	LCD_UI_Shader();  //页面显示
}

