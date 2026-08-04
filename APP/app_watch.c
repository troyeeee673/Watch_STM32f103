/**
  * @file       app_watch.c
  * @author     yht
  * @version    V1.0.0
  * @date       20260611
  * @brief      手表应用入口与页面调度。
  */

#include "app_watch.h"
#include "Menu.h"

/// @brief 初始化应用层。
///
/// @note 原有页面各自维护静态状态，此处无需额外初始化。
void App_Init(void)
{
}

/// @brief 运行一次手表应用主循环。
///
/// @note 当前页面流程仍使用原有的阻塞式页面函数，保持行为不变。
void App_Run(void)
{
    int sClockSelect;

    /* 显示首页时钟，获取用户选择 */
    sClockSelect = First_Page_Clock();
    if (sClockSelect == 1)
    {
        Menu();           /* 进入菜单页面 */
    }
    else if (sClockSelect == 2)
    {
        SettingPage();    /* 进入设置页面 */
    }
}