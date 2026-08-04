#include "stm32f10x.h"
#include "Menu.h"
#include "MyRTC.h"
#include "OLED.h"
#include "Key.h"
#include "LED.h"
#include "setTime.h"
#include "Menu.h"
#include "MPU6050.h"
#include "Delay.h"
#include <math.h>
#include "Dino.h"
#include "AD.h"
#include "bsp_board.h"
#include "battery_service.h"
#include "motion_service.h"
#include "drv_led.h"

uint8_t key_num = 0;
void Peripheral_Init(void)
{
	Bsp_Init();
}

/*---------------首页时钟----------------*/
//显示电池电量
uint16_t ADValue;//存放AD值
float VBAT;//存放电池电压
int Battery_Capacity;//电量显示

void Show_Battery(void)
{
	BatteryInfo info = BatteryService_GetInfo();

	ADValue = info.raw;
	VBAT = info.voltage;
	Battery_Capacity = info.percent;

	OLED_ShowNum(85, 4, Battery_Capacity, 3, OLED_6X8);
	OLED_ShowChar(103, 4, '%', OLED_6X8);

	if(Battery_Capacity==100)OLED_ShowImage(110,0,16,16,Battery);
	else if(Battery_Capacity>=10&&Battery_Capacity<100)
	{
		OLED_ShowImage(110,0,16,16,Battery);
		OLED_ClearArea((112+Battery_Capacity/10),5,(10-Battery_Capacity/10),6);
		OLED_ClearArea(85,4,6,8);
	}
	else
	{
		OLED_ShowImage(110,0,16,16,Battery);
		OLED_ClearArea(112,5,10,6);
		OLED_ClearArea(85,4,12,8);
	}
}
void Show_Clock_UI(void)
{
	Show_Battery();
	MyRTC_ReadTime();//读取时间
	OLED_Printf(0, 0, OLED_6X8, "%d-%d-%d", MyRTC_Time[0], MyRTC_Time[1], MyRTC_Time[2]);
	OLED_Printf(16, 16, OLED_12X24, "%02d:%02d:%02d", MyRTC_Time[3], MyRTC_Time[4], MyRTC_Time[5]);
	OLED_ShowString(0, 48, "菜单", OLED_8X16);
	OLED_ShowString(96, 48, "设置", OLED_8X16);
}

int clkFlag = 1;//当前光标在菜单选项处，如果==2，表示在设置处

int First_Page_Clock(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		//上一项
		if(key_num == 1)
		{
			clkFlag --;
			if(clkFlag <= 0)
				clkFlag = 2;
		}
		//下一项
		else if(key_num == 2)
		{
			clkFlag++;
			if(clkFlag > 2)
				clkFlag = 1;
		}
			
		//确认
		else if(key_num == 3)
		{
			OLED_Clear();
			OLED_Update();
			return clkFlag;
		}
		
		else if(key_num == 4)
		{
			DrvLed_SetPowerHold(1);
		}
		
		switch(clkFlag)
		{
			case 1:
				Show_Clock_UI();
				OLED_ReverseArea(0, 48, 32, 16);
				OLED_Update();
				break;
			case 2:
				Show_Clock_UI();
				OLED_ReverseArea(96, 48, 32, 16);
				OLED_Update();
				break;
				
		}
	}
}


/*---------------设置界面----------------*/
void Show_SettingPage_UI(void)
{
	OLED_ShowImage(0, 0, 16, 16, Return);//显示返回图标
	OLED_ShowString(0, 16, "日期时间设置", OLED_8X16);
	
}

int setFlag = 1;
int SettingPage(void)
{
	while(1)
	{
		key_num = Key_GetNum();
		uint8_t set_flag_temp = 0;
		//上一项
		if(key_num == 1)
		{
			setFlag --;
			if(setFlag <= 0)
				setFlag = 2;
		}
		//下一项
		else if(key_num == 2)
		{
			setFlag++;
			if(setFlag > 2)
				setFlag = 1;
		}
			
		//确认
		else if(key_num == 3)
		{
			OLED_Clear();
			OLED_Update();
			set_flag_temp = setFlag;
		}
		//返回键被选中
		if(set_flag_temp == 1)
		{
			return 0;
		}
		//设置日期时间被选中
		else if(set_flag_temp == 2)
		{
			setTime();
		}
		
		switch(setFlag)
		{
			case 1:
				Show_SettingPage_UI();
				OLED_ReverseArea(0, 0, 16, 16);
				OLED_Update();
				break;
			case 2:
				Show_SettingPage_UI();
				OLED_ReverseArea(0, 16, 96, 16);
				OLED_Update();
				break;
				
		}
	}
}


/*---------------滑动菜单界面-----------------*/

uint8_t pre_selection ;//上次的选项
uint8_t target_selection;//目标选项
uint8_t pre_x = 48;//上一次选项的x坐标，应该是位于中心的
uint8_t Speed = 4;//滑动速度
uint8_t move_flag ;//是否移动标志位，1表示移动，0表示停止移动



void Menu_Animation(void)
{
	OLED_Clear();
	OLED_ShowImage(42, 10, 44, 44, Frame);
	if(pre_selection < target_selection)//向左移
	{
		pre_x -= Speed;
		if(pre_x == 0)
		{
			pre_selection++;
			move_flag = 0;		
			pre_x = 48;
		}
	}
	else if(pre_selection > target_selection)
	{
		pre_x += Speed;
		if(pre_x == 96)
		{
			pre_selection--;
			move_flag = 0;		
			pre_x = 48;
		}
	}
	
	if(pre_selection >= 1)
	{
		OLED_ShowImage(pre_x - 48, 16, 32, 32, Menu_Graph[pre_selection - 1]);
	}
	if(pre_selection >= 2)
	{
		OLED_ShowImage(pre_x - 96, 16, 32, 32, Menu_Graph[pre_selection - 2]);
	}
	OLED_ShowImage(pre_x, 16, 32, 32, Menu_Graph[pre_selection]);
	OLED_ShowImage(pre_x + 48, 16, 32, 32, Menu_Graph[pre_selection + 1]);
	OLED_ShowImage(pre_x + 96, 16, 32, 32, Menu_Graph[pre_selection + 2]);
	OLED_Update();
	
}

void Set_Selection(uint8_t move, uint8_t Pre_selection, uint8_t Target_selection)
{
	if(move == 1)
	{
		pre_selection = Pre_selection;
		target_selection = Target_selection;		
	}
	Menu_Animation();
}

//从滑动菜单到秒表界面的跳转界面
//从上向下移动图标
void MenuToFunction(void)
{
	for(uint8_t i=0;i<=6;i++)
	{
		OLED_Clear();
			if(pre_selection>=1)
		{
			OLED_ShowImage(pre_x-48,16+8*i,32,32,Menu_Graph[pre_selection-1]);
		}
		
		
		OLED_ShowImage(pre_x,16+8*i,32,32,Menu_Graph[pre_selection]);
		OLED_ShowImage(pre_x+48,16+8*i,32,32,Menu_Graph[pre_selection+1]);
		
		OLED_Update();
	}
	
}

uint8_t menu_flag = 1;

int Menu(void)
{
	move_flag = 1;
	uint8_t DirectFlag = 2;//1表示移动到上一项，2表示移动到下一项
	while(1)
	{
		key_num = Key_GetNum();
		uint8_t menu_flag_temp = 0;
		//上一项
		if(key_num == 1)
		{
			DirectFlag = 1;
			move_flag = 1;
			menu_flag --;
			if(menu_flag <= 0)
				menu_flag = 7;
		}
		//下一项
		else if(key_num == 2)
		{
			DirectFlag = 2;
			move_flag = 1;
			menu_flag++;
			if(menu_flag > 7)
				menu_flag = 1;
		}
			
		//确认
		else if(key_num == 3)
		{
			OLED_Clear();
			OLED_Update();
			menu_flag_temp = menu_flag;
		}
		//返回键被选中
		if(menu_flag_temp == 1)
		{
			return 0;
		}
		//设置日期时间被选中
		else if(menu_flag_temp == 2){MenuToFunction();StopWatch();}
		else if(menu_flag_temp == 3){MenuToFunction();LED();}
		else if(menu_flag_temp == 4){MenuToFunction();MPU6050();}
		else if(menu_flag_temp == 5){MenuToFunction();Game();}
		else if(menu_flag_temp == 6){MenuToFunction();Emoji();}
		else if(menu_flag_temp == 7){MenuToFunction(); Gradienter();}
		
		if(menu_flag == 1)
		{
			if(DirectFlag == 1)Set_Selection(move_flag, 1, 0);
				else if(DirectFlag == 2)Set_Selection(move_flag, 0, 0);
		}
		else
		{
			if(DirectFlag == 1)Set_Selection(move_flag, menu_flag, menu_flag - 1);
				else if(DirectFlag == 2)Set_Selection(move_flag, menu_flag - 2, menu_flag -1);
		}
	}
}


/*---------------秒表-----------------*/

uint8_t hour, min, sec;

void Show_StopWatch_UI(void)
{
	OLED_ShowImage(0,0,16,16,Return);
	OLED_Printf(32,20,OLED_8X16,"%02d:%02d:%02d",hour,min,sec);
	OLED_ShowString(8,44,"开始",OLED_8X16);
	OLED_ShowString(48,44,"停止",OLED_8X16);
	OLED_ShowString(88,44,"清除",OLED_8X16);
	
}

uint8_t start_timing_flag;//1表示开始计时，0表示停止计时

void StopWatch_Tick(void)
{
	static uint16_t count = 0;
	count ++;
	if(count == 1000)
	{
		count = 0;//这里刚开始忘记将count置0了，这样只会在count溢出后再次计数到1000时才会进行一次秒表+1S的操作，导致计时时间不对
		if(start_timing_flag)
		{
			sec++;
			if(sec >= 60)
			{
				sec = 0;
				min++;
			}
				
			if(min >= 60)
			{
				min = 0;
				hour ++;
			}
				
			if(hour > 99)
				hour = 0;
				
		}
	}
	
	
}
uint8_t stopwatch_flag = 1;//秒表标志位

int StopWatch(void)
{
	while(1)
	{
		key_num=Key_GetNum();
		uint8_t stopwatch_flag_temp=0;
		if(key_num==1)//上一项
		{
			stopwatch_flag--;
			if(stopwatch_flag<=0)stopwatch_flag=4;
		}
		else if(key_num==2)//下一项
		{
			stopwatch_flag++;
			if(stopwatch_flag>=5)stopwatch_flag=1;
		}
		else if(key_num==3)//确认
		{
			OLED_Clear();
			OLED_Update();
			stopwatch_flag_temp=stopwatch_flag;
		}
		
		if(stopwatch_flag_temp==1){return 0;}
		
		
		switch(stopwatch_flag)
		{
			case 1:
				Show_StopWatch_UI();
				OLED_ReverseArea(0,0,16,16);
				OLED_Update();
				break;
			
			case 2:
				Show_StopWatch_UI();
				if(key_num == 3)//这里刚开始没有进行判断确认按键是否按下，直接进行start_tinming_flag的赋值，这会导致不需要确认按键按下，只要光标移动到了某个选项就会开始执行开始计时或停止计时
					start_timing_flag=1;
				OLED_ReverseArea(8,44,32,16);
				OLED_Update();
				break;
			
			case 3:
				Show_StopWatch_UI();
				if(key_num == 3)
					start_timing_flag=0;
				OLED_ReverseArea(48,44,32,16);
				OLED_Update();
				break;
			
			case 4:
				Show_StopWatch_UI();
				if(key_num == 3)
				{
					start_timing_flag=0;
					hour=min=sec=0;
				}
				OLED_ReverseArea(88,44,32,16);
				OLED_Update();
				break;
		}
	}
}


/*---------------手电筒----------------*/

void Show_LED_UI(void)
{
	OLED_ShowImage(0, 0, 16, 16, Return);
	OLED_ShowString(20, 20, "OFF", OLED_12X24);
	OLED_ShowString(72, 20, "ON", OLED_12X24);
	
}

uint8_t LED_flag = 1;
int LED(void)
{
	while(1)
	{
		key_num=Key_GetNum();
		uint8_t LED_flag_temp=0;
		if(key_num==1)//上一项
		{
			LED_flag--;
			if(LED_flag<=0)LED_flag=3;
		}
		else if(key_num==2)//下一项
		{
			LED_flag++;
			if(LED_flag>=4)LED_flag=1;
		}
		else if(key_num==3)//确认
		{
			OLED_Clear();
			OLED_Update();
			LED_flag_temp=LED_flag;
		}
		
		if(LED_flag_temp==1){return 0;}
		
		
		switch(LED_flag)
		{
			case 1:
				Show_LED_UI();
				OLED_ReverseArea(0,0,16,16);
				OLED_Update();
				break;
			
			case 2:
				Show_LED_UI();
				LED_OFF();
				OLED_ReverseArea(20, 20, 36, 24);
				OLED_Update();
				break;
			
			case 3:
				Show_LED_UI();
				LED_ON();
				OLED_ReverseArea(72, 20, 24, 24);
				OLED_Update();
				break;
			
		}
	}
}



/*---------------MPU6050----------------*/

//存放数据的变量
int16_t ax, ay, az, gx, gy, gz;//存放用MPU6050得到的加速度和角速度
float roll_a, pitch_a;//存放加速度计解算的欧拉角
float roll_g, pitch_g, yaw_g;//存放陀螺仪解算的欧拉角
float Roll, Pitch, Yaw;//存放互补滤波后的欧拉角
float a = 0.9;//互补滤波系数
float Delta_t = 0.005;//采样周期
double pi = 3.1415927;


void MPU6050_Calculation(void)
{
	MotionAngle angle;

	MotionService_Update();
	angle = MotionService_GetAngle();
	Roll = angle.roll;
	Pitch = angle.pitch;
	Yaw = angle.yaw;
}

void Show_MPU6050_UI(void)
{
	OLED_ShowImage(0, 0, 16, 16, Return);
	OLED_Printf(0, 16, OLED_8X16, "Roll: %.2f", Roll);
	OLED_Printf(0, 32, OLED_8X16, "Pitch:%.2f", Pitch);
	OLED_Printf(0, 48, OLED_8X16, "Yaw:  %.2f", Yaw);
}

int MPU6050(void)
{
    while(1)
    {
        key_num=Key_GetNum();
        if(key_num==3)
        {
            OLED_Clear();
            OLED_Update();
            return 0;
        }

        OLED_Clear();
        MPU6050_Calculation();
        Show_MPU6050_UI();
        OLED_ReverseArea(0, 0, 16, 16);
        OLED_Update();
    }
}


/*---------------游戏----------------*/
void Show_Game_UI(void)
{
	OLED_ShowImage(0,0,16,16,Return);
	OLED_ShowString(0,16,"谷歌小恐龙",OLED_8X16);
}

uint8_t game_flag=1;
int Game(void)
{
	while(1)
	{
		key_num=Key_GetNum();
		uint8_t game_flag_temp=0;
		if(key_num==1)//上一项
		{
			game_flag--;
			if(game_flag<=0)game_flag=2;
		}
		else if(key_num==2)//下一项
		{
			game_flag++;
			if(game_flag>=3)game_flag=1;
		}
		else if(key_num==3)//确认
		{
			OLED_Clear();
			OLED_Update();
			game_flag_temp=game_flag;
		}
		
		if(game_flag_temp==1){return 0;}
		else if(game_flag_temp==2){DinoGame_Pos_Init();DinoGame_Animation();}
		
		switch(game_flag)
		{
			case 1:
				Show_Game_UI();
				OLED_ReverseArea(0,0,16,16);
				OLED_Update();
				break;
			
			case 2:
				Show_Game_UI();
				LED_OFF();
				OLED_ReverseArea(0,16,80,16);
				OLED_Update();
				break;
			
			
		
		}
	}
}

/*---------------表情-----------------*/

void Show_Emoji_UI(void)
{
	//闭眼
	for(uint8_t i = 0 ;i < 3; i++)
	{
		OLED_Clear();
		OLED_ShowImage(30, 10 + i, 16, 16, Eyebrow[0]);
		OLED_ShowImage(82, 10 + i, 16, 16, Eyebrow[1]);
		OLED_DrawEllipse(40, 32, 6, 6 - i, 1);//左眼
		OLED_DrawEllipse(88, 32, 6, 6 - i, 1);//右眼
		OLED_ShowImage(54, 40, 20, 20, Mouth);
		OLED_Update();
		Delay_ms(100);
	}
	
	//睁眼
	for(uint8_t i = 0 ;i < 3; i++)
	{
		OLED_Clear();
		OLED_ShowImage(30, 12 - i, 16, 16, Eyebrow[0]);
		OLED_ShowImage(82, 12 - i, 16, 16, Eyebrow[1]);
		OLED_DrawEllipse(40, 32, 6, 4 + i, 1);//左眼
		OLED_DrawEllipse(88, 32, 6, 4 + i, 1);//右眼
		OLED_ShowImage(54, 40, 20, 20, Mouth);
		OLED_Update();
		Delay_ms(100);
	}
	
	Delay_ms(500);
	
	
}


int Emoji(void)
{
	while(1)
    {
        key_num=Key_GetNum();
        if(key_num==3)
        {
            OLED_Clear();
            OLED_Update();
            return 0;
        }
		Show_Emoji_UI();
	}
}


/*---------------水平仪-----------------*/

int16_t my_min(int16_t a, int16_t b)
{
	return a < b ? a : b;
}
void Show_Gradienter_UI(void)
{
    MPU6050_Calculation();
    OLED_DrawCircle(64, 32, 30, 0);
    
    // 计算小球圆心相对大圆圆心的偏移
    int16_t dx = -Roll;   // 注意符号，保持和你的原始逻辑一致
    int16_t dy = Pitch;
    
    int16_t max_radius = 30 - 4;  // 大圆半径减去小球半径
    
    // 计算距离
    float distance = sqrt(dx * dx + dy * dy);
    
    // 如果超出范围，按比例缩放
    if (distance > max_radius) {
        float scale = max_radius / distance;
        dx = (int16_t)(dx * scale);
        dy = (int16_t)(dy * scale);
    }
    
    int16_t x_pos = 64 + dx;
    int16_t y_pos = 32 + dy;
    
    OLED_DrawCircle(x_pos, y_pos, 4, 1);
}
int Gradienter(void)
{
	while(1)
    {
        key_num=Key_GetNum();
        if(key_num==3)
        {
            OLED_Clear();
            OLED_Update();
            return 0;
        }
		OLED_Clear();
		Show_Gradienter_UI();
		OLED_Update();
	}
}




