#include "AD.h"
#include "drv_adc.h"

void AD_Init(void)
{
	DrvAdc_Init();
}

uint16_t AD_GetValue(void)
{
	return DrvAdc_ReadRaw();
}
