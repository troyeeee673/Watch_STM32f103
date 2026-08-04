LVGL 体现在哪里

  OV-Watch 里 LVGL 主要体现在“手表 UI 层”：

  1. Software/OV_Watch/User/GUI_App
     这是界面代码的核心目录，负责手表各页面、控件、界面初始化、页面切换等。

  2. Software/OV_Watch/User/Func
     README 提到如果改 UI App 或新增 UI App，可以在仿真器中改好后复制 Func 和 GUI_App 到 Keil 工程的 User 目录，说明这两
     部分是 UI 业务逻辑和页面逻辑的主要承载层。

  3. 页面切换逻辑
     README 中明确使用 lv_scr_load_anim() 做页面切换动画，并用栈保存页面历史，实现返回上一级页面。这是 LVGL 在项目中比较
     能讲清楚的亮点：不是简单点亮屏幕，而是做了多页面 UI 管理。

  4. Windows 仿真
     仓库有 lv_sim_vscode_win，README 也说明可以在 Windows + VSCode 下仿真 LVGL UI，便于先开发界面，再移植到 Keil 工程
     中。

  FreeRTOS 体现在哪里

  FreeRTOS 主要体现在“任务调度和系统组织”：

  1. Software/OV_Watch/Core/Src/freertos.c
     这是 CubeMX/STM32 工程中典型的 FreeRTOS 入口文件，通常负责创建任务、启动调度器。

  2. Software/OV_Watch/User/Tasks
     这是用户任务层目录，说明项目把业务功能拆成任务来跑，例如 UI 刷新、按键处理、传感器采集、数据更新、低功耗处理等。

  3. Software/OV_Watch/Middlewares
     工程目录包含 Middlewares，这是 STM32Cube 工程中 FreeRTOS、LVGL 等中间件常见放置位置。

  4. 项目架构
     OV-Watch 不是裸机 while 循环项目，而是 FreeRTOS + LVGL 的组合：FreeRTOS 负责多任务调度，LVGL 负责图形界面，外设
     BSP/驱动负责 LCD、触摸、MPU6050、RTC、蓝牙、EEPROM 等硬件交互。

  作为简历项目，建议怎么复刻

  不要一上来复刻完整手表硬件。完整 OV-Watch 焊接难、调试链路长，而且你简历真正需要体现的是“你掌握了 FreeRTOS + LVGL +
  STM32 项目架构”。推荐三阶段复刻。

  第一阶段：软件仿真复刻

  目标：跑通 LVGL UI，能改页面。

  你要做：

  1. 拉取 OV-Watch 仓库。
  2. 先跑 lv_sim_vscode_win。
  3. 修改一个页面，比如主页、菜单页、设置页。
  4. 增加一个自己的页面，例如“天气页 / 计步页 / 系统信息页”。
  5. 实现页面跳转和返回栈。

  简历可写：

  > 基于 LVGL 实现智能手表多页面 UI，完成主页、菜单页、设置页等界面复刻，并基于页面栈实现页面跳转与返回逻辑，支持动画切
  > 换与 PC 端仿真调试。

  第二阶段：开发板移植复刻

  目标：在真实 STM32 板子上跑起来。

  建议硬件：

  - 优先：FryPi，因为作者就是为降低 OV-Watch 复刻难度做的 STM32F411 开发板。
  - 也可以：STM32F411RE / STM32F407 开发板 + SPI LCD 屏。
  - 不建议一开始直接焊 OV-Watch 原板。

  你要做：

  1. 用 STM32CubeMX 配 FreeRTOS。
  2. 移植 LCD 驱动和 LVGL 显示接口。
  3. 建一个 LVGL 刷新任务。
  4. 建一个按键/触摸任务。
  5. 建一个传感器模拟任务，例如模拟步数、心率、电量。
  6. 用队列或全局数据结构把传感器数据传给 UI 页面。

  简历可写：

  > 在 STM32F411 平台上移植 LVGL 图形库，基于 FreeRTOS 拆分 UI 刷新、按键输入、传感器数据更新等任务，实现任务间数据同步
  > 和智能手表界面动态刷新。

  第三阶段：做出自己的差异化功能

  这是简历里最关键的部分。只复刻别人项目，价值有限；你要加自己的改动。

  推荐加 2-3 个功能：

  1. 低功耗优化
     做运行模式、睡眠模式、唤醒模式。用 RTC 或按键唤醒。能测电流更好。

  2. BootLoader / OTA
     复刻作者的 BootLoader + APP 分离思路。哪怕不做蓝牙 OTA，也可以做串口 Ymodem 升级。

  3. 数据存储
     用 Flash 或 EEPROM 保存设置，比如亮度、主题、上次页面、计步数。

  4. 传感器接入
     接 MPU6050 做抬腕唤醒或计步，或者接心率模块做简单峰值检测。

  5. UI 架构重构
     把页面注册、页面跳转、事件分发封装成自己的小框架。

  简历可写：

  > 设计 BootLoader + APP 双分区升级方案，通过串口 Ymodem 实现应用固件升级；设计低功耗状态机，实现运行、睡眠、关机三种模
  > 式切换，并通过 RTC/按键完成系统唤醒。

  建议你的复刻路线

  最稳路线：

  1. 先跑通 lv_sim_vscode_win。
  2. 读 User/GUI_App、User/Func、User/Tasks。
  3. 在仿真器里新增一个页面。
  4. 用 FryPi 或 STM32F411 开发板移植 LVGL。
  5. FreeRTOS 建 3 个任务：UITask、InputTask、SensorTask。
  6. 加 Flash 保存设置。
  7. 最后再考虑 BootLoader 或低功耗。

  简历项目名称示例

  > 基于 STM32F411 + FreeRTOS + LVGL 的智能手表系统设计

  简历描述示例

  > 基于 STM32F411 平台设计智能手表系统，使用 FreeRTOS 进行多任务调度，拆分 UI 刷新、按键输入、传感器采集与数据存储任
  > 务；移植 LVGL 图形库并实现多页面手表 UI、动画切换和页面返回栈；完成 LCD、触摸/按键、RTC、Flash 等外设驱动适配，并实
  > 现设置参数持久化与低功耗睡眠唤醒流程。

  这段比“复刻 OV-Watch 项目”更适合简历，因为它强调的是你做了什么，而不是照搬了哪个开源项目。