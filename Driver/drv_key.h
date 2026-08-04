/**
  * @file       drv_key.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库的独立按键设备驱动。
  */

#ifndef _DRV_KEY_H_
#define _DRV_KEY_H_

#include <stdint.h>
#include "stm32f10x.h"

/// @brief 按键设备号枚举。
typedef enum
{
    emKeyDevNum0 = 0,
    emKeyDevNum1,
    emKeyDevNum2,
} emKeyDevNumTdf;

/// @brief 按键有效触发电平枚举。
typedef enum
{
    emKeyActiveLevel_Low  = 0,  /* 低电平有效 */
    emKeyActiveLevel_High = 1,  /* 高电平有效 */
} emKeyActiveLevelTdf;

/// @brief 按键按下/释放状态枚举。
typedef enum
{
    emKeyStatus_Released = 0,   /* 按键释放 */
    emKeyStatus_Pressed  = 1,   /* 按键按下 */
} emKeyStatusTdf;

/// @brief 按键静态硬件参数结构体。
typedef struct
{
    GPIO_TypeDef            *pstGpioBase;    /* GPIO 端口基地址 */
    uint16_t                 usGpioPin;      /* GPIO 引脚号 */
    emKeyActiveLevelTdf      emActiveLevel;  /* 有效触发电平 */
} stKeyStaticParamTdf;

/// @brief 按键运行参数结构体。
typedef struct
{
    emKeyStatusTdf           emCurrentStatus;  /* 当前按键状态 */
} stKeyRunningParamTdf;

/// @brief 按键设备参数结构体（静态参数 + 运行参数）。
typedef struct
{
    stKeyStaticParamTdf      stStaticParam;   /* 静态硬件参数 */
    stKeyRunningParamTdf     stRunningParam;  /* 运行时状态 */
} stKeyDeviceParamTdf;

/// @brief 兼容层按键 ID 枚举。
typedef enum
{
    DRV_KEY_NONE = 0,
    DRV_KEY_PREV,       /* 上一项按键 */
    DRV_KEY_NEXT,       /* 下一项按键 */
    DRV_KEY_OK          /* 确认按键 */
} DrvKeyId;

const stKeyDeviceParamTdf *c_pstGetKeyDeviceParam(emKeyDevNumTdf emDevNum);
emKeyStatusTdf emKeyReadStatus(emKeyDevNumTdf emDevNum);
void vKeyDeviceInit(stKeyStaticParamTdf *pstInit, emKeyDevNumTdf emDevNum);

void DrvKey_Init(void);
uint8_t DrvKey_IsPressed(DrvKeyId key);

#endif