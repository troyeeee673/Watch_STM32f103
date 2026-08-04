#include "stm32f10x.h"  
#include "OLED.h"
#include "Key.h"
#include "Delay.h"
#include <stdlib.h>
#include <math.h>

struct Object_Position{
	uint8_t minX,minY,maxX,maxY;
};

//显示游戏分数
int Score;
void Show_Score(void)
{
	OLED_ShowNum(98, 0, Score, 5, OLED_6X8);
	
}

//显示地面
uint16_t Ground_pos;//数组索引
void Show_Ground(void)
{
	if(Ground_pos <= 128)
	{
		for(uint8_t i = 0 ;i < 128;i++)
		{
			OLED_DisplayBuf[7][i] = Ground[i + Ground_pos];
		}
	}
	else
	{
		for(uint8_t i=0; i<255-Ground_pos; i++)
		{
			OLED_DisplayBuf[7][i] = Ground[i+Ground_pos];
		}
		for(uint8_t i=255-Ground_pos; i<128; i++)
		{
			OLED_DisplayBuf[7][i] = Ground[i-(255-Ground_pos)];
		}
	}
	
}

//障碍物跟随地面向左移动
uint8_t Barrier_pos = 0;
uint8_t Barrier_flag = 0;
struct Object_Position barrier;
void Show_Barrier(void)
{
	//只有当前一个障碍物已经完全离开屏幕时才取一次新的随机数，否则障碍物会一直变化
	if(Barrier_pos >= 143)
		Barrier_flag = rand() % 3;
	OLED_ShowImage(127 - Barrier_pos, 44, 16, 18, Barrier[Barrier_flag]);
	
	barrier.minX=127-Barrier_pos;
	barrier.maxX=143-Barrier_pos;
	barrier.minY=44;
	barrier.maxY=62;
}


//云朵移动动画
uint8_t Cloud_pos;

void Show_Cloud(void)
{
	OLED_ShowImage(127-Cloud_pos,9,16,8,Cloud);
}

uint8_t Jump_Pos;
extern uint8_t key_num;
uint16_t jump_t;//跳跃时长
uint8_t Jump_Pos;//跳跃位移
extern double pi;
uint8_t Dino_jump_flag = 0;//0表示奔跑， 1表示跳跃

struct Object_Position dino;

void Show_Dino(void)
{
	key_num = Key_GetNum();
	if(key_num == 1) Dino_jump_flag = 1;
	Jump_Pos=28*sin((float)(pi*jump_t/1000));
	
	if(Dino_jump_flag==0)
	{
		if(Cloud_pos%2==0)OLED_ShowImage(0,44,16,18,Dino[0]);
		else OLED_ShowImage(0,44,16,18,Dino[1]);
	}
	
	else
	{
		OLED_ShowImage(0,44-Jump_Pos,16,18,Dino[2]);
	}
	dino.minX=0;
	dino.maxX=16;
	dino.minY=44-Jump_Pos;
	dino.maxY=62-Jump_Pos;
}

int isColliding(struct Object_Position *a,struct Object_Position *b)
{
	if((a->maxX>b->minX)&&(a->minX<b->maxX)&&(a->maxY>b->minY)&&(a->minY<b->maxY))
	{
		OLED_Clear();
		OLED_ShowString(28,24,"Game Over",OLED_8X16);
		OLED_Update();
		Delay_s(1);
		OLED_Clear();
		OLED_Update();
		return 1;
	}
	return 0;
}

//整合游戏界面动画的函数
int DinoGame_Animation(void)
{
	
	while(1)
	{
		int return_flag;
		OLED_Clear();
		Show_Score();
		Show_Ground();
		Show_Barrier();
		Show_Cloud();
		Show_Dino();
		OLED_Update();
		return_flag = isColliding(&dino, &barrier);
		if(return_flag == 1)
		{
			return 0;//返回上级菜单
		}
	}


}




void Dino_Tick(void)
{
	static uint8_t score_count = 0 ;//刚开始这里没有声明为静态变量，导致每一次进入函数score_count都为0，不会进行分数增加
	static uint8_t ground_count = 0;
	static uint8_t cloud_count = 0;
	score_count ++;
	ground_count++;
	cloud_count ++;
	//每100毫秒进行一次分数增加
	if(score_count >= 100)
	{
		score_count = 0;
		Score ++;
	}
	//每隔20ms地面向左移动一个像素点
	if(ground_count >= 20)
	{
		ground_count = 0;
		Ground_pos ++;
		Barrier_pos++;
		if(Ground_pos >= 256)
		{
			Ground_pos = 0;
		}
		if(Barrier_pos >= 144)Barrier_pos = 0;
		
	}
	//每隔50ms云朵向做移动一个像素
	if(cloud_count >= 50)
	{
		cloud_count = 0;
		Cloud_pos ++;
		if(Cloud_pos >= 200) Cloud_pos = 0;//这里给了一定延时，让云朵不是移出屏幕后立马又出现在屏幕上
	}
	if(Dino_jump_flag == 1)
	{
		jump_t ++;
		if(jump_t >= 1000)
		{
			jump_t = 0;
			Dino_jump_flag = 0;
		}
	}
}

void DinoGame_Pos_Init(void)
{
	Score=Ground_pos=Barrier_pos=Cloud_pos=Jump_Pos=0;
}
