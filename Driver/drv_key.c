/**
  * @file       drv_key.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库的独立按键设备驱动。
  */

#include "drv_key.h"
#include "project_config.h"
#include <string.h>

/// @brief 按键设备实例数组。
static stKeyDeviceParamTdf s_astKeyDevice[KEY_DEV_NUM];

/// @brief 将静态参数拷贝到设备实例中。
///
/// @param pstInit     静态参数指针。
/// @param emDevNum    设备号。
static void s_vKeyStaticParamCopy(stKeyStaticParamTdf *pstInit, emKeyDevNumTdf emDevNum)
{
    memcpy(&s_astKeyDevice[emDevNum].stStaticParam, pstInit, sizeof(stKeyStaticParamTdf));
}

/// @brief 获取按键设备参数指针。
///
/// @param emDevNum    设备号。
///
/// @retval 只读设备参数指针。
const stKeyDeviceParamTdf *c_pstGetKeyDeviceParam(emKeyDevNumTdf emDevNum)
{
    return &s_astKeyDevice[emDevNum];
}

/// @brief 从 GPIO 读取按键状态。
///
/// @param emDevNum    设备号。
///
/// @retval 按键按下/释放状态。
emKeyStatusTdf emKeyReadStatus(emKeyDevNumTdf emDevNum)
{
    uint8_t ucPinLevel;
    emKeyStatusTdf emStatus;

    /* 读取 GPIO 引脚电平 */
    ucPinLevel = GPIO_ReadInputDataBit(s_astKeyDevice[emDevNum].stStaticParam.pstGpioBase,
                                       s_astKeyDevice[emDevNum].stStaticParam.usGpioPin);

    /* 与有效触发电平比较 */
    if (ucPinLevel == s_astKeyDevice[emDevNum].stStaticParam.emActiveLevel)
    {
        emStatus = emKeyStatus_Pressed;
    }
    else
    {
        emStatus = emKeyStatus_Released;
    }

    /* 更新运行参数中的当前状态 */
    s_astKeyDevice[emDevNum].stRunningParam.emCurrentStatus = emStatus;
    return emStatus;
}

/// @brief 初始化单个按键设备。
///
/// @param pstInit     静态参数指针。
/// @param emDevNum    设备号。
void vKeyDeviceInit(stKeyStaticParamTdf *pstInit, emKeyDevNumTdf emDevNum)
{
    s_vKeyStaticParamCopy(pstInit, emDevNum);
    s_astKeyDevice[emDevNum].stRunningParam.emCurrentStatus = emKeyStatus_Released;
}

/// @brief 初始化所有板载按键。
void DrvKey_Init(void)
{
    stKeyStaticParamTdf stKeyPrev;
    stKeyStaticParamTdf stKeyNext;
    stKeyStaticParamTdf stKeyOk;
    GPIO_InitTypeDef stGpioInit;

    /* 使能 GPIO 时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    /* 配置按键引脚为上拉输入 */
    stGpioInit.GPIO_Mode = GPIO_Mode_IPU;
    stGpioInit.GPIO_Speed = GPIO_Speed_50MHz;

    /* KEY_PREV: PB1 */
    stGpioInit.GPIO_Pin = GPIO_Pin_1;
    GPIO_Init(GPIOB, &stGpioInit);

    /* KEY_OK: PA4, KEY_NEXT: PA6 */
    stGpioInit.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_6;
    GPIO_Init(GPIOA, &stGpioInit);

    /* 注册三个按键设备 */
    stKeyPrev.pstGpioBase = GPIOB;
    stKeyPrev.usGpioPin = GPIO_Pin_1;
    stKeyPrev.emActiveLevel = emKeyActiveLevel_Low;   /* 低电平有效 */
    vKeyDeviceInit(&stKeyPrev, KEY_PREV);

    stKeyNext.pstGpioBase = GPIOA;
    stKeyNext.usGpioPin = GPIO_Pin_6;
    stKeyNext.emActiveLevel = emKeyActiveLevel_Low;
    vKeyDeviceInit(&stKeyNext, KEY_NEXT);

    stKeyOk.pstGpioBase = GPIOA;
    stKeyOk.usGpioPin = GPIO_Pin_4;
    stKeyOk.emActiveLevel = emKeyActiveLevel_Low;
    vKeyDeviceInit(&stKeyOk, KEY_OK);
}

/// @brief 兼容接口：读取指定按键是否被按下。
///
/// @param key    兼容层按键 ID。
///
/// @retval 按下返回 TRUE，否则返回 FALSE。
uint8_t DrvKey_IsPressed(DrvKeyId key)
{
    switch (key)
    {
        case DRV_KEY_PREV:
        {
            return emKeyReadStatus(KEY_PREV) == emKeyStatus_Pressed;
        }
        case DRV_KEY_NEXT:
        {
            return emKeyReadStatus(KEY_NEXT) == emKeyStatus_Pressed;
        }
        case DRV_KEY_OK:
        {
            return emKeyReadStatus(KEY_OK) == emKeyStatus_Pressed;
        }
        default:
        {
            return FALSE;
        }
    }
}