/**
  * @file       battery_service.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      电池电压采样与电量估算服务。
  */

#ifndef _BATTERY_SERVICE_H_
#define _BATTERY_SERVICE_H_

#include <stdint.h>

/// @brief 电池采样结果结构体。
typedef struct
{
    uint16_t raw;      /* ADC 原始采样值（均值滤波后） */
    float voltage;     /* 电池电压（V） */
    uint8_t percent;   /* 电量百分比（0-100） */
} BatteryInfo;

void BatteryService_Init(void);
BatteryInfo BatteryService_GetInfo(void);

#endif