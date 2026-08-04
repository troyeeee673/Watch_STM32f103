/**
  * @file       drv_adc.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库的 ADC1 单通道驱动。
  */

#ifndef _DRV_ADC_H_
#define _DRV_ADC_H_

#include <stdint.h>

void DrvAdc_Init(void);
uint16_t DrvAdc_ReadRaw(void);

#endif