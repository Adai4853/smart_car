#include "display.h"
#include "headfile.h"

extern PosiPidNode mpid;
extern PosiPidNode epid;
extern InrcPidNode slpid;
extern InrcPidNode srpid;
extern  float motospeed;
extern int decision;

extern float kp_w; 
//extern int AD_G_Left,AD_G_LeftM,AD_G_Middle,AD_G_RightM,AD_G_Right;
struct DataShowFunctionNode DataShowFunction ;
extern MainStatusNode MainStatus;

struct DataShowFunctionNode DataShowFunction =
{
	PAGE1,
	S_PAGE1,
	LINE0,
};

void PageSelect(void)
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
//		case KEY_MENU:
//		{
//			DataShowFunction.PageStatus -= 1;
//			if (DataShowFunction.PageStatus < FIRST_PAGE)
//				DataShowFunction.PageStatus = LAST_PAGE;
////			lcd_clear_simspi(WHITE);
//			lcd_clear(BLACK);
////			OLED_Cls();
//		}
//		break;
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
		}
	}
	break;
//	case SWITCH1_ON: //switch打开时
//	{
//		switch (KeyMessage.KeyValue)
//		{
//		case KEY_START:
//		{
//			DataShowFunction.SPageStatus += 1;
//			if (DataShowFunction.SPageStatus > LAST_SPAGE)
//				DataShowFunction.SPageStatus = FIRST_SAGE;
//			OLED_Cls();
//		}
//		break;
//		case KEY_MENU:
//		{
//			DataShowFunction.SPageStatus -= 1;
//			if (DataShowFunction.SPageStatus < FIRST_SAGE)
//				DataShowFunction.SPageStatus = LAST_SPAGE;
//			OLED_Cls();
//		}
//		break;
//		}
//	}
//	break;
  default:break;
	}
}



void ChangeParameter(int page, int choose)
{
	switch (SwitchMessage.SwitchValue)
	{        
	case SWITCH_NULL:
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
//				DebugI(&ccdam.Threshold,1);
				break;
			case 5:
				break;
			case 6:
				DebugF(&chuku_flag,1);
				break;
			case 7:
				DebugI(&ku,1);
				break;
			case 8:
				break;
			}
		 }
		break;
		case 2://page2
		 {
			switch (choose)
			{
			case 1:
				DebugF(&KP, 0.05);
				break;
			case 2:
				DebugF(&KD, 1);
				break;
			case 3:
				DebugF(&KI, 0.01);
				break;
			case 4:
				DebugF(&mpid.kp, 0.05);
				break;
      case 5:
				DebugF(&mpid.kd, 5);
				break;     
			case 6:
				break;
			case 7:
				break;
			case 8:
				break;	
			}
		 }
		  break;
		case 3://page3
		 {
			switch (choose)
			{
			case 1:
//				DebugF(&srpid.kp,10);
//			  DebugF(&slpid.kp,10);
				break;
			case 2:
//				DebugF(&srpid.ki,5);
//			  DebugF(&slpid.ki,5);
				break;
			case 3:
//				DebugF(&srpid.kd,5);
//			  DebugF(&slpid.kd,5);
				break;
			case 4:
				break;
			case 5:
				break;
			case 6:
				DebugF(&motospeed,5);
				break;
			case 7:
				break;
			
			}
		 }
		break;
		case 4://page4
		 {
			switch (choose)
			{
			case 1:
//				DebugI(&MotorPwmInfo.duty_target, 10);
		break;
			}
		 }
		break;
		 
		 case 7://page7
		 {
			switch (choose)
			{
			case 1:
				DebugI(&huandaovar.huandao_flag, 1);
		break;
				case 8:
				DebugI(&decision,1);
		break;
			}
		 }
		 break;
		 
			case 8://page5
		 {
			switch (choose)
			{
			case 1:
				DebugF(&motospeed,5);
				break;
			case 4:
				DebugF(&srpid.ki,5);
			  DebugF(&slpid.ki,5);
				break;
			case 5:
				DebugF(&srpid.kp,5);
			  DebugF(&slpid.kp,5);
				break;
			case 6:
				DebugF(&srpid.kd,10);
			  DebugF(&slpid.kd,10);
				break;
			}
		 }
		break;
	}
}
}

void lcdCar(void)
{
	switch (SwitchMessage.SwitchValue)
	{
	  case SWITCH_NULL:
	   {
		  switch (DataShowFunction.PageStatus)
		   {
	 	    case PAGE1: 
		    {
              lcd_showstr(PAGE_NUM_X-20,7, "P1");
					 lcd_showstr(0,0,"adc1");       lcd_showuint16(8*8,0,DataShow.left1);
		    	 lcd_showstr(0,1,"adc2");       lcd_showuint16(8*8,1,DataShow.LM1);
					 lcd_showstr(0,2,"adc3");       lcd_showuint16(8*8,2,DataShow.middle1);
		    	 lcd_showstr(0,3,"adc4");       lcd_showuint16(8*8,3,DataShow.RM1);
           lcd_showstr(0,4,"adc5");       lcd_showuint16(8*8,4,DataShow.Right1);
					
					 lcd_showstr(0,5,"chuku_flag");       lcd_showuint16(8*8,5,chuku_flag);
					 lcd_showstr(0,6,"ku");     lcd_showint32(8*8,6,ku,5);
					  lcd_showstr(0,7,"ruku_flag");       lcd_showuint16(8*8,7,ruku_flag);
//					 lcd_showstr(0,6,"ADCL2");       lcd_showuint16(8*8,6,DataShow.left2);
//		    	 lcd_showstr(0,7,"ADCM2");       lcd_showuint16(8*8,7,DataShow.middle2);
//					 lcd_showstr(0,8,"ADCR2");       lcd_showuint16(8*8,8,DataShow.right2);
				
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
		    case PAGE2: 
		    {
               lcd_showstr(PAGE_NUM_X-20,7 , "P2");
		    	 lcd_showstr(0,0,"kp");       lcd_showfloat (7*8,0,KP,4,2);
		    	 lcd_showstr(0,1,"kd");        lcd_showfloat(7*8,1,KD,4,2);		
					 lcd_showstr(0,2,"ki");        lcd_showfloat(7*8,2,KI,4,2);		
 					 
					 lcd_showstr(0,3,"kmp");        lcd_showfloat(7*8,3,mpid.kp,4,2);
		    	 lcd_showstr(0,4,"kmd");        lcd_showfloat(7*8,4,mpid.kd,4,2);		

					 lcd_showstr(0,5,"curr4");       lcd_showfloat(8*8,5,wrong4,4,2);
           lcd_showstr(0,6,"error1");        lcd_showfloat(8*8,6,error1,4,2);				
           lcd_showstr(0,7,"zhijiao");       lcd_showuint16(7*8,7,zhijiaowan);					
          lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				case PAGE3: 
		    {
               lcd_showstr(PAGE_NUM_X-20,7 , "P2");
//		    	 lcd_showstr(0,0,"error1");        lcd_showfloat(8*8,0,error1,4,2);	
//					 lcd_showstr(0,1,"error2");        lcd_showfloat(8*8,1,error2,4,2);			
		       lcd_showstr(0,0,"Now_VL");        lcd_showfloat(7*8,0,Now_V.left,4,2);
           lcd_showstr(0,1,"Now_VR");        lcd_showfloat(7*8,1,Now_V.right,4,2);
					 lcd_showstr(0,2,"Exp.l");         lcd_showfloat(7*8,2,Exp_V.left,4,2);
					 lcd_showstr(0,3,"Exp.r");    lcd_showfloat(7*8,3,Exp_V.right,4,2);
					 lcd_showstr(0,4,"motor");     lcd_showint32(7*8,4,moto,5);
					 lcd_showstr(0,5,"motor");     lcd_showint32(7*8,5,motospeed,5);

					 lcd_showstr(0,6,"len.r");     lcd_showfloat(7*8,6,EncoderData.rightLength,4,2);
					lcd_showstr(0,7,"len.l");     lcd_showfloat(7*8,7,EncoderData.leftLength,4,2);
					
		    	 lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				case PAGE4: 
		    {
               lcd_showstr(PAGE_NUM_X-20,7 , "P4");
           lcd_showstr(0,0,"ADC1");       lcd_showuint16(7*8,0,ADC[0]);
					 lcd_showstr(0,1,"ADC5");       lcd_showuint16(7*8,1,ADC[4]);
					 lcd_showstr(0,2,"ADC3");       lcd_showuint16(7*8,2,ADC[2]);
		    	 lcd_showstr(0,3,"ADC2");       lcd_showuint16(7*8,3,ADC[1]);
		    	 lcd_showstr(0,4,"ADC4");       lcd_showuint16(7*8,4,ADC[3]);
           lcd_showstr(0,5,"sancha");       lcd_showuint16(8*8,5,key_sancha);
					 lcd_showstr(0,6,"ad_sum");       lcd_showuint16(7*8,6,dianganqiangdu);
		  		 lcd_showstr(0,7,"ROAD");     lcd_showint32(7*8,7,MainStatus,5);
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				case PAGE5: 
		    {
					
					lcd_showstr_simspi(PAGE_NUM_X-20,7 , "P5");
           lcd_showstr(0,0,"ADCL2");       lcd_showuint16(8*8,0,DataShow.left2);
		    	 lcd_showstr(0,1,"ADCM2");       lcd_showuint16(8*8,1,DataShow.middle2);
					 lcd_showstr(0,2,"ADCR2");       lcd_showuint16(8*8,2,DataShow.right2);
					 
		    	 lcd_showstr(0,3,"curr1");       lcd_showfloat(8*8,3,wrong1,4,2);
					 lcd_showstr(0,4,"curr4");       lcd_showfloat(8*8,4,wrong4,4,2);
           lcd_showstr(0,5,"error1");        lcd_showfloat(8*8,5,error1,4,2);	
					
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				
				case PAGE6: 
		    {
					
					lcd_showstr_simspi(PAGE_NUM_X-20,7 , "P6");

//					 lcd_showstr(0,0,"roll");       lcd_showfloat(7*8,0,roll.angle,4,2);
//					 lcd_showstr(0,1,"pitch");       lcd_showfloat(7*8,1,pitch.angle,4,2);
				 	 lcd_showstr(0,2,"yaw");       lcd_showfloat(7*8,2,y_angle,4,2);

					 lcd_showstr(0,5,"ADC7");       lcd_showuint16(7*8,5,ADC[6]);
		    	 lcd_showstr(0,3,"ADC6");       lcd_showuint16(7*8,3,ADC[5]);
		    	 lcd_showstr(0,4,"ADC8");       lcd_showuint16(7*8,4,ADC[7]);
					 lcd_showstr(0,6,"curr1");       lcd_showfloat(8*8,6,wrong1,4,2);
					 lcd_showstr(0,7,"error1");        lcd_showfloat(8*8,7,error1,4,2);	
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				
				case PAGE7: 
		    {
					
					lcd_showstr_simspi(PAGE_NUM_X-20,7 , "P7");
//           lcd_showstr(0,0,"ADC0 ");       lcd_showuint16(7*8,0,AD_max[0]);
//		    	 lcd_showstr(0,1,"ADC1 ");       lcd_showuint16(7*8,1,AD_max[1]);
//					 lcd_showstr(0,2,"ADC2");       lcd_showuint16(7*8,2,AD_max[2]);
//		    	 lcd_showstr(0,3,"ADC3");       lcd_showuint16(7*8,3,AD_max[3]);
//					 lcd_showstr(0,4,"ADC4");       lcd_showuint16(7*8,4,AD_max[4]);
//           lcd_showstr(0,5,"ADC5");       lcd_showuint16(7*8,5,AD_max[5]);
//					
//					 lcd_showstr(0,6,"ADC6");       lcd_showuint16(7*8,6,AD_max[6]);
//					 lcd_showstr(0,7,"ADC7");       lcd_showuint16(7*8,7,AD_max[7]);
					
				   lcd_showstr(0,0,"Flag1");       lcd_showuint16(8*8,0,yuanhuan_Flag1);
		    	 lcd_showstr(0,1,"Flag2");       lcd_showuint16(8*8,1,yuanhuan_Flag2);
					 lcd_showstr(0,2,"Flag3");       lcd_showuint16(8*8,2,yuanhuan_Flag3);
		    	 lcd_showstr(0,3,"Flag4");       lcd_showuint16(8*8,3,yuanhuan_Flag4);
           lcd_showstr(0,4,"zuohuan");     lcd_showuint16(8*8,4,zuohuan);
					 lcd_showstr(0,5,"youhuan");     lcd_showuint16(8*8,5,youhuan);
           lcd_showstr(0,6,"key_huandao");     lcd_showuint16(10*8,6,huandaovar.huandao_flag);
           lcd_showstr(0,7,"decision");     lcd_showuint16(10*8,7,decision);
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				
				case PAGE8: 
		    {
					
					lcd_showstr_simspi(PAGE_NUM_X-20,7 , "P8");

					lcd_showstr(0,0,"zhijiao");       lcd_showuint16(7*8,0,zhijiaowan);		
          lcd_showstr(0,1,"len.l");     lcd_showfloat(7*8,1,EncoderData.leftLength,4,2);
					lcd_showstr(0,2,"las.l");     lcd_showfloat(7*8,2,last_lenthL,4,2);


//			  	 lcd_showstr(0,0,"moto");    lcd_showfloat(8*8,0,motospeed,4,2);
//					 lcd_showstr(0,1,"Now_VL");    lcd_showfloat(8*8,1,Now_V.left,4,2);
//           lcd_showstr(0,2,"Now_VR");    lcd_showfloat(8*8,2,Now_V.right,4,2);
//				   lcd_showstr(0,3,"ki");    lcd_showfloat(8*8,3,slpid.ki,4,2);
//					 lcd_showstr(0,4,"kp");    lcd_showfloat(8*8,4,slpid.kp,4,2);
//					 lcd_showstr(0,5,"kd");    lcd_showfloat(8*8,5,slpid.kd,4,2);
//					 lcd_showstr(0,6,"pwm1");      lcd_showint32(7*8,6,MotorPwm.duty_motor1,5);
//					 lcd_showstr(0,7,"pwm2");      lcd_showint32(7*8,7,MotorPwm.duty_motor2,5);
//		    	 lcd_showstr(0,1,"Flag2");       lcd_showuint16(8*8,1,yuanhuan_Flag2);
//					 lcd_showstr(0,2,"Flag3");       lcd_showuint16(8*8,2,yuanhuan_Flag3);
//		    	 lcd_showstr(0,3,"Flag4");       lcd_showuint16(8*8,3,yuanhuan_Flag4);
//           lcd_showstr(0,4,"zuohuan");     lcd_showuint16(8*8,4,zuohuan);
//					 lcd_showstr(0,5,"youhuan");     lcd_showuint16(8*8,5,youhuan);
           
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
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
				   lcd_showstr(0,3,"ki");    lcd_showfloat(8*8,3,srpid.ki,4,2);
           lcd_showstr(0,6,"kp");    lcd_showfloat(8*8,6,slpid.kp,4,2);
					 lcd_showstr(0,7,"moto");    lcd_showfloat(8*8,7,motospeed,4,2);			
               lcd_showstr(PAGE_NUM_X-10,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
				
				case PAGE2: 
		    {
           lcd_showstr(PAGE_NUM_X-11,PAGE_NUM_Y, "P2");
           lcd_showstr(0,0,"ADC0 4");       lcd_showuint16(7*8,0,ADC_MIN[0]);
		    	 lcd_showstr(0,1,"ADC1 3");       lcd_showuint16(7*8,1,ADC_MIN[1]);
					 lcd_showstr(0,2,"ADC2");       lcd_showuint16(7*8,2,ADC_MIN[2]);
		    	 lcd_showstr(0,3,"ADC5 7");       lcd_showuint16(7*8,3,ADC_MIN[5]);
           lcd_showstr(0,4,"ADC6");       lcd_showuint16(7*8,4,ADC_MIN[6]);
               lcd_showstr(PAGE_NUM_X-20,DataShowFunction.LineStatus - 1 , "<-");
		    }break;
			}
				
	    }break;
		 
		 case SWITCH2_ON:
	   {}break;
	}
}




//用户界面(OLED)
void AppDataShowFunction(void)
{
	PageSelect();															   //选择页面
	ChangeParameter(DataShowFunction.PageStatus, DataShowFunction.LineStatus); //参数修改，仅在switch全部关闭时有效
	lcdCar();
}
