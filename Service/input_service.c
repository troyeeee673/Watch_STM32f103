/**
  * @file       input_service.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于按键设备驱动的输入事件服务。
  */

#include "input_service.h"
#include "drv_key.h"
#include "project_config.h"

uint8_t Key_Num;
int press_time;

/// @brief 读取当前按键状态并映射为事件值。
///
/// @retval 当前输入事件。
static uint8_t s_ucInputServiceGetState(void)
{
    /* 检查上一项按键 */
    if (DrvKey_IsPressed(DRV_KEY_PREV))
    {
        return INPUT_EVENT_PREV_CLICK;
    }
    /* 检查下一项按键 */
    else if (DrvKey_IsPressed(DRV_KEY_NEXT))
    {
        return INPUT_EVENT_NEXT_CLICK;
    }
    /* 检查确认按键长按 */
    else if (DrvKey_IsPressed(DRV_KEY_OK) && press_time > INPUT_SERVICE_LONG_PRESS_THRESHOLD_MS)
    {
        return INPUT_EVENT_OK_LONG;
    }
    /* 检查确认按键短按 */
    else if (DrvKey_IsPressed(DRV_KEY_OK))
    {
        return INPUT_EVENT_OK_CLICK;
    }

    return INPUT_EVENT_NONE;
}

/// @brief 初始化输入服务。
void InputService_Init(void)
{
    Key_Num = INPUT_EVENT_NONE;
    press_time = 0;
    DrvKey_Init();
}

/// @brief 输入服务周期执行函数。
///
/// @note 由 1ms BSP 节拍调用。在按键释放时产生事件，保持原有行为。
void InputService_Tick(void)
{
    static uint8_t s_ucScanCount = 0;
    static uint8_t s_ucCurrentKeyState = INPUT_EVENT_NONE;
    static uint8_t s_ucLastKeyState = INPUT_EVENT_NONE;

    /* 累计确认按键按下时间 */
    if (DrvKey_IsPressed(DRV_KEY_OK))
    {
        press_time++;
    }
    else
    {
        press_time = 0;
    }

    /* 按扫描间隔周期检查按键状态 */
    s_ucScanCount++;
    if (s_ucScanCount >= INPUT_SERVICE_SCAN_INTERVAL_MS)
    {
        s_ucScanCount = 0;
        s_ucLastKeyState = s_ucCurrentKeyState;
        s_ucCurrentKeyState = s_ucInputServiceGetState();

        /* 按键释放时产生事件（上升沿触发） */
        if (s_ucLastKeyState != INPUT_EVENT_NONE && s_ucCurrentKeyState == INPUT_EVENT_NONE)
        {
            Key_Num = s_ucLastKeyState;
        }
    }
}

/// @brief 获取并清除当前输入事件。
///
/// @retval 当前输入事件。
InputEvent InputService_GetEvent(void)
{
    InputEvent emEvent;

    if (Key_Num != INPUT_EVENT_NONE)
    {
        emEvent = (InputEvent)Key_Num;
        Key_Num = INPUT_EVENT_NONE;  /* 读取后清除事件 */
        return emEvent;
    }

    return INPUT_EVENT_NONE;
}