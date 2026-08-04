#include "Key.h"
#include "input_service.h"

void Key_Init(void)
{
	InputService_Init();
}

uint8_t Key_GetNum(void)
{
	return (uint8_t)InputService_GetEvent();
}

void Key_Tick(void)
{
	InputService_Tick();
}

void Key3_Tick(void)
{
}
