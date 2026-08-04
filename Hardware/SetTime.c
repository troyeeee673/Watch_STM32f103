#include "stm32f10x.h"
#include "MyRTC.h"
#include "OLED.h"
#include "Key.h"


extern uint8_t key_num;



void Show_SetTime_FirstUI(void)
{
	OLED_ShowImage(0, 0, 16, 16, Return);//显示退出图标
	OLED_Printf(0, 16, OLED_8X16, "年:%4d", MyRTC_Time[0]);
	OLED_Printf(0, 32, OLED_8X16, "月:%2d", MyRTC_Time[1]);
	OLED_Printf(0, 48, OLED_8X16, "日:%2d", MyRTC_Time[2]);
	
}

void Show_SetTime_SecondUI(void)
{
	OLED_Printf(0, 0, OLED_8X16, "时:%2d", MyRTC_Time[3]);
	OLED_Printf(0, 16, OLED_8X16, "分:%2d", MyRTC_Time[4]);
	OLED_Printf(0, 32, OLED_8X16, "秒:%2d", MyRTC_Time[5]);
	
}


void changeRTC_Time(uint8_t i, uint8_t flag)
{
	if(flag == 1)
		MyRTC_Time[i] ++;
	else MyRTC_Time[i]--;
	MyRTC_SetTime();
}

int setYear(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		if(key_num == 1)//数值加一
		{
			changeRTC_Time(0, 1);
		}
		else if(key_num == 2)//数值减一
		{
			changeRTC_Time(0, 0);
		}
		else if(key_num == 3)//保存并退出
		{
			return 0;
		}
		Show_SetTime_FirstUI();
		OLED_ReverseArea(24,16,32,16);
		OLED_Update();
	}
}
	
int setMonth(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		if(key_num == 1)//数值加一
		{
			changeRTC_Time(1, 1);
			if(MyRTC_Time[1] > 12)//越界判断
			{
				MyRTC_Time[1] = 1;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 2)//数值减一
		{
			changeRTC_Time(1, 0);
			if(MyRTC_Time[1] == 0)
			{
				MyRTC_Time[1] = 12;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 3)//保存并退出
		{
			return 0;
		}
		Show_SetTime_FirstUI();
		OLED_ReverseArea(24,32,16,16);
		OLED_Update();

	}
}
	
int setDay(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		if(key_num == 1)//数值加一
		{
			changeRTC_Time(2, 1);
			if(MyRTC_Time[2] > 31)
			{
				MyRTC_Time[2] = 1;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 2)//数值减一
		{
			changeRTC_Time(2, 0);
			if(MyRTC_Time[2] == 0)
			{
				MyRTC_Time[2] = 31;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 3)//保存并退出
		{
			return 0;
		}
		Show_SetTime_FirstUI();
		OLED_ReverseArea(24,48,16,16);
		OLED_Update();
	}
}
	
int setHour(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		if(key_num == 1)//数值加一
		{
			changeRTC_Time(3, 1);
			if(MyRTC_Time[3] > 24)
			{
				MyRTC_Time[3] = 0;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 2)//数值减一
		{
			changeRTC_Time(3, 0);
			if(MyRTC_Time[3] < 0)
			{
				MyRTC_Time[3] = 23;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 3)//保存并退出
		{
			return 0;
		}
		Show_SetTime_SecondUI();
		OLED_ReverseArea(24,0,16,16);
		OLED_Update();
	}
}

int setMin(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		if(key_num == 1)//数值加一
		{
			changeRTC_Time(4, 1);
			if(MyRTC_Time[4] > 59)
			{
				MyRTC_Time[4] = 0;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 2)//数值减一
		{
			changeRTC_Time(4, 0);
			if(MyRTC_Time[4] < 0)
			{
				MyRTC_Time[4] = 59;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 3)//保存并退出
		{
			return 0;
		}
		Show_SetTime_SecondUI();
		OLED_ReverseArea(24,16,16,16);
		OLED_Update();
	}
}
	
int setSec(void)
{
	while(1)	
	{
		key_num = Key_GetNum();
		if(key_num == 1)//数值加一
		{
			changeRTC_Time(5, 1);
			if(MyRTC_Time[5] > 59)
			{
				MyRTC_Time[5] = 0;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 2)//数值减一
		{
			changeRTC_Time(5, 0);
			if(MyRTC_Time[5] < 0)
			{
				MyRTC_Time[5] = 59;
				MyRTC_SetTime();
			}
		}
		else if(key_num == 3)//保存并退出
		{
			return 0;
		}
		Show_SetTime_SecondUI();
		OLED_ReverseArea(24,32,16,16);
		OLED_Update();
	}
}
	

int set_time_flag = 1;

int setTime(void)
{
	while(1)
	{
		uint8_t set_time_flag_temp = 0;
		key_num = Key_GetNum();
		//上一项
		if(key_num == 1)
		{
			set_time_flag --;
			if(set_time_flag <= 0)
				set_time_flag = 7;
		}
		//下一项
		else if(key_num == 2)
		{
			set_time_flag++;
			if(set_time_flag >= 8)
				set_time_flag = 1;
		}
			
		//确认
		else if(key_num == 3)
		{
			OLED_Clear();
			OLED_Update();
			set_time_flag_temp = set_time_flag;
		}
		
		if(set_time_flag_temp == 1) return 0;//返回
		else if(set_time_flag_temp == 2) {setYear();} //年
		else if(set_time_flag_temp == 3) {setMonth();} //月
		else if(set_time_flag_temp == 4) {setDay();} //日
		else if(set_time_flag_temp == 5) {setHour();} //时
		else if(set_time_flag_temp == 6) {setMin();} //分
		else if(set_time_flag_temp == 7) {setSec();} //秒

			
		switch(set_time_flag)
		{
			case 1:
				OLED_Clear();
				Show_SetTime_FirstUI();
				OLED_ReverseArea(0, 0, 16, 16);
				OLED_Update();
				break;
			case 2:
				OLED_Clear();
				Show_SetTime_FirstUI();
				OLED_ReverseArea(0, 16, 16, 16);
				OLED_Update();
				break;
			case 3:
				OLED_Clear();
				Show_SetTime_FirstUI();
				OLED_ReverseArea(0, 32, 16, 16);
				OLED_Update();
				break;
				
			case 4:
				OLED_Clear();
				Show_SetTime_FirstUI();
				OLED_ReverseArea(0, 48, 16, 16);
				OLED_Update();
				break;
			case 5:
				OLED_Clear();
				Show_SetTime_SecondUI();
				OLED_ReverseArea(0, 0, 16, 16);
				OLED_Update();
				break;
			case 6:
				OLED_Clear();
				Show_SetTime_SecondUI();
				OLED_ReverseArea(0, 16, 16, 16);
				OLED_Update();
				break;
			case 7:
				OLED_Clear();
				Show_SetTime_SecondUI();
				OLED_ReverseArea(0, 32, 16, 16);
				OLED_Update();
				break;
			
		}
	}
}
