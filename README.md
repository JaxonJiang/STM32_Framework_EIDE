# 单LED学习工程

本阶段只保留PC13低电平有效的一颗LED，每500ms翻转一次；没有按键、串口、RS485、通信协议、状态命令或诊断输出。沿用原有37个芯片配置，接线不随芯片目标改变。默认8MHz外部晶振，接线与频率尚未实物验证。

打开stm32_framework.code-workspace，选择与芯片匹配的EIDE目标，重新构建。查看源码顺序：Core/main.c → App/app.c → BSP/bsp.c → App/app_tasks.c → Services/Indicators/indicator_service.c → BSP/Board/LED/bsp_led.c。

APP_LED_PERIOD_MS=10表示每10ms检查一次；APP_LED_NORMAL_INTERVAL_MS=500表示每500ms翻转一次，完整亮灭约1秒。调度器仍在主循环中运行，SysTick只更新时间。Bsp_Init()现在没有时间参数；IndicatorService_Init(now_ms)记录闪烁起点。

初始化失败会停止业务，需调试定位后复位。编译器运行库保留无输入输出设备的占位实现，不支持printf/scanf串口重定向。没有执行器和在线故障恢复机制。

串口、按键、CRC、RingBuffer、命令、诊断及状态机实现已从本工程删除，后面按学习进度逐项添加。修改前完整ZIP备份：E:/Learning/Exercises/Other_Data/.led_only_work/STM32_Framework_EIDE-main_before.zip。验证见Docs/VALIDATION.md。

保留原始框架的基础层级，只添加一个LED模块。BSP/Peripheral暂时预留；其他外设和组件不提前创建模块目录，实际需要时再添加。

Platform/SPL保留完整23个源文件和23个头文件，未使用的官方驱动仅供后续接入，当前不编译、不初始化。当前应用仍只有一个LED，未恢复串口或按键等BSP业务模块。
