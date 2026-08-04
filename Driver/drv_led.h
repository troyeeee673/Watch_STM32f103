/**
  * @file       drv_led.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库的 LED 设备驱动。
  */

#ifndef _DRV_LED_H_
#define _DRV_LED_H_

#include <stdint.h>
#include "stm32f10x.h"

/// @brief LED 设备号枚举。
typedef enum
{
    emLedDevNum0 = 0,
} emLedDevNumTdf;

/// @brief LED 点亮电平枚举。
typedef enum
{
    emLedOnLevel_Low  = 0,  /* 低电平点亮 */
    emLedOnLevel_High = 1,  /* 高电平点亮 */
} emLedOnLevelTdf;

/// @brief LED 当前状态枚举。
typedef enum
{
    emLedStatus_Off = 0,    /* LED 熄灭 */
    emLedStatus_On  = 1,    /* LED 点亮 */
} emLedStatusTdf;

/// @brief 电源保持输出状态枚举。
typedef enum
{
    emPowerHoldStatus_Disable = 0,  /* 关闭电源保持 */
    emPowerHoldStatus_Enable  = 1,  /* 使能电源保持 */
} emPowerHoldStatusTdf;

/// @brief LED 静态硬件参数结构体。
typedef struct
{
    GPIO_TypeDef        *pstGpioBase;   /* GPIO 端口基地址 */
    uint16_t             usGpioPin;     /* GPIO 引脚号 */
    emLedOnLevelTdf      emOnLevel;     /* 点亮电平 */
} stLedStaticParamTdf;

/// @brief LED 运行参数结构体。
typedef struct
{
    emLedStatusTdf       emCurrentStatus;  /* 当前 LED 状态 */
} stLedRunningParamTdf;

/// @brief LED 设备参数结构体（静态参数 + 运行参数）。
typedef struct
{
    stLedStaticParamTdf  stStaticParam;   /* 静态硬件参数 */
    stLedRunningParamTdf stRunningParam;  /* 运行时状态 */
} stLedDeviceParamTdf;

/// @brief 兼容层 LED 状态枚举。
typedef enum
{
    DRV_LED_OFF = 0,
    DRV_LED_ON = 1
} DrvLedState;

const stLedDeviceParamTdf *c_pstGetLedDeviceParam(emLedDevNumTdf emDevNum);
void vLedDeviceInit(stLedStaticParamTdf *pstInit, emLedDevNumTdf emDevNum);
void vLedSetStatus(emLedDevNumTdf emDevNum, emLedStatusTdf emStatus);
void vLedOn(emLedDevNumTdf emDevNum);
void vLedOff(emLedDevNumTdf emDevNum);
void vPowerHoldSetStatus(emPowerHoldStatusTdf emStatus);

void DrvLed_Init(void);
void DrvLed_Set(DrvLedState state);
void DrvLed_SetPowerHold(uint8_t enabled);

#endif