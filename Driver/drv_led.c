/**
  * @file       drv_led.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于 STM32F10x 标准外设库的 LED 设备驱动。
  */

#include "drv_led.h"
#include "project_config.h"
#include <string.h>

/// @brief LED 设备实例数组。
static stLedDeviceParamTdf s_astLedDevice[LED_DEV_NUM];

/// @brief 根据运行状态更新 LED GPIO 输出电平。
///
/// @param emDevNum    设备号。
static void s_vLedUpdatePinLevel(emLedDevNumTdf emDevNum)
{
    uint8_t ucOutput;

    /* 根据点亮电平和当前状态异或得到实际输出电平 */
    ucOutput = !(s_astLedDevice[emDevNum].stStaticParam.emOnLevel ^
                 s_astLedDevice[emDevNum].stRunningParam.emCurrentStatus);

    GPIO_WriteBit(s_astLedDevice[emDevNum].stStaticParam.pstGpioBase,
                  s_astLedDevice[emDevNum].stStaticParam.usGpioPin,
                  (BitAction)ucOutput);
}

/// @brief 获取 LED 设备参数指针。
///
/// @param emDevNum    设备号。
///
/// @retval 只读设备参数指针。
const stLedDeviceParamTdf *c_pstGetLedDeviceParam(emLedDevNumTdf emDevNum)
{
    return &s_astLedDevice[emDevNum];
}

/// @brief 初始化单个 LED 设备。
///
/// @param pstInit     静态参数指针。
/// @param emDevNum    设备号。
void vLedDeviceInit(stLedStaticParamTdf *pstInit, emLedDevNumTdf emDevNum)
{
    memcpy(&s_astLedDevice[emDevNum].stStaticParam, pstInit, sizeof(stLedStaticParamTdf));
    s_astLedDevice[emDevNum].stRunningParam.emCurrentStatus = emLedStatus_Off;
    s_vLedUpdatePinLevel(emDevNum);
}

/// @brief 设置 LED 状态。
///
/// @param emDevNum    设备号。
/// @param emStatus    目标状态。
void vLedSetStatus(emLedDevNumTdf emDevNum, emLedStatusTdf emStatus)
{
    s_astLedDevice[emDevNum].stRunningParam.emCurrentStatus = emStatus;
    s_vLedUpdatePinLevel(emDevNum);
}

/// @brief 打开 LED。
///
/// @param emDevNum    设备号。
void vLedOn(emLedDevNumTdf emDevNum)
{
    vLedSetStatus(emDevNum, emLedStatus_On);
}

/// @brief 关闭 LED。
///
/// @param emDevNum    设备号。
void vLedOff(emLedDevNumTdf emDevNum)
{
    vLedSetStatus(emDevNum, emLedStatus_Off);
}

/// @brief 设置电源保持 GPIO 状态。
///
/// @param emStatus    电源保持状态。
void vPowerHoldSetStatus(emPowerHoldStatusTdf emStatus)
{
    if (emStatus == emPowerHoldStatus_Enable)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_12);
        GPIO_ResetBits(GPIOB, GPIO_Pin_13);
    }
    else
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_12);
        GPIO_SetBits(GPIOB, GPIO_Pin_13);
    }
}

/// @brief 初始化板载 LED 和电源保持 GPIO。
void DrvLed_Init(void)
{
    stLedStaticParamTdf stBoardLed;
    GPIO_InitTypeDef stGpioInit;

    /* 使能 GPIOB 时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    /* 配置 PB15(LED)、PB12/PB13(电源保持) 为推挽输出 */
    stGpioInit.GPIO_Mode = GPIO_Mode_Out_PP;
    stGpioInit.GPIO_Pin = GPIO_Pin_15 | GPIO_Pin_12 | GPIO_Pin_13;
    stGpioInit.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &stGpioInit);

    /* 注册板载 LED 设备：PB15，低电平点亮 */
    stBoardLed.pstGpioBase = GPIOB;
    stBoardLed.usGpioPin = GPIO_Pin_15;
    stBoardLed.emOnLevel = emLedOnLevel_Low;
    vLedDeviceInit(&stBoardLed, LED_BOARD);

    /* 默认关闭电源保持 */
    vPowerHoldSetStatus(emPowerHoldStatus_Disable);
}

/// @brief 兼容接口：设置板载 LED 状态。
///
/// @param state    目标 LED 状态。
void DrvLed_Set(DrvLedState state)
{
    if (state == DRV_LED_ON)
    {
        vLedOn(LED_BOARD);
    }
    else
    {
        vLedOff(LED_BOARD);
    }
}

/// @brief 兼容接口：设置电源保持输出。
///
/// @param enabled    TRUE 使能电源保持。
void DrvLed_SetPowerHold(uint8_t enabled)
{
    if (enabled)
    {
        vPowerHoldSetStatus(emPowerHoldStatus_Enable);
    }
    else
    {
        vPowerHoldSetStatus(emPowerHoldStatus_Disable);
    }
}