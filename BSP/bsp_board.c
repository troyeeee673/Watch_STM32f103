/**
  * @file       bsp_board.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      板级支持包初始化与节拍分发。
  */

#include "bsp_board.h"
#include "OLED.h"
#include "MyRTC.h"
#include "Timer.h"
#include "input_service.h"
#include "battery_service.h"
#include "motion_service.h"
#include "drv_led.h"
#include "Menu.h"
#include "Dino.h"

/// @brief 初始化板级设备与服务。
void Bsp_Init(void)
{
    OLED_Init();              /* OLED 显示屏初始化 */
    OLED_Clear();             /* 清屏 */
    MyRTC_Init();             /* RTC 实时时钟初始化 */
    InputService_Init();      /* 输入服务初始化（按键驱动 + 事件检测） */
    DrvLed_Init();            /* LED 驱动初始化 */
    MotionService_Init();     /* 姿态服务初始化（MPU6050 + 互补滤波） */
    BatteryService_Init();    /* 电池服务初始化（ADC 采样） */
    Timer_Init();             /* 定时器初始化 */
}

/// @brief 将 1ms 定时器节拍分发到各个周期性模块。
///
/// @note 由 TIM2_IRQHandler 调用。
void Bsp_Tick1ms(void)
{
    InputService_Tick();      /* 按键扫描与事件检测 */
    StopWatch_Tick();         /* 秒表计时 */
    Dino_Tick();              /* 小恐龙游戏帧更新 */
}