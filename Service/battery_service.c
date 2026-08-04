/**
  * @file       battery_service.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      电池电压采样与电量估算服务。
  */

#include "battery_service.h"
#include "drv_adc.h"
#include "project_config.h"

/// @brief 初始化电池服务。
void BatteryService_Init(void)
{
    DrvAdc_Init();
}

/// @brief 获取滤波后的电池信息。
///
/// @retval 包含 ADC 原始值、电压和电量百分比的结构体。
BatteryInfo BatteryService_GetInfo(void)
{
    BatteryInfo stInfo;
    uint32_t ulSum = 0;
    uint16_t usIndex;
    int16_t sPercent;

    /* 多次采样累加，实现均值滤波 */
    for (usIndex = 0; usIndex < BATTERY_SAMPLE_COUNT; usIndex++)
    {
        ulSum += DrvAdc_ReadRaw();
    }

    /* 计算平均 ADC 值 */
    stInfo.raw = (uint16_t)(ulSum / BATTERY_SAMPLE_COUNT);

    /* ADC 值换算为电压值（V） */
    stInfo.voltage = (float)stInfo.raw / BATTERY_ADC_FULL_SCALE * BATTERY_ADC_REFERENCE_VOLTAGE;

    /* 线性映射为电量百分比 */
    sPercent = (int16_t)((int32_t)(stInfo.raw - BATTERY_RAW_EMPTY) * 100 /
                         (BATTERY_RAW_FULL - BATTERY_RAW_EMPTY));

    /* 限幅到 0-100% */
    if (sPercent < 0)
    {
        sPercent = 0;
    }
    else if (sPercent > 100)
    {
        sPercent = 100;
    }

    stInfo.percent = (uint8_t)sPercent;
    return stInfo;
}