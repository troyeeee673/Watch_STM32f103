#include "LED.h"
#include "drv_led.h"

void LED_Init(void)
{
	DrvLed_Init();
}

void LED_ON(void)
{
	DrvLed_Set(DRV_LED_ON);
}

void LED_OFF(void)
{
	DrvLed_Set(DRV_LED_OFF);
}
