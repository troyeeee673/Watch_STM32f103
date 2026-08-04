/**
  * @file       input_service.h
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      基于按键设备驱动的输入事件服务。
  */

#ifndef _INPUT_SERVICE_H_
#define _INPUT_SERVICE_H_

#include <stdint.h>

/// @brief 应用层输入事件枚举。
typedef enum
{
    INPUT_EVENT_NONE       = 0,  /* 无事件 */
    INPUT_EVENT_PREV_CLICK = 1,  /* 上一项按键短按 */
    INPUT_EVENT_NEXT_CLICK = 2,  /* 下一项按键短按 */
    INPUT_EVENT_OK_CLICK   = 3,  /* 确认按键短按 */
    INPUT_EVENT_OK_LONG    = 4,  /* 确认按键长按 */
} InputEvent;

extern uint8_t Key_Num;
extern int press_time;

void InputService_Init(void);
void InputService_Tick(void);
InputEvent InputService_GetEvent(void);

#endif