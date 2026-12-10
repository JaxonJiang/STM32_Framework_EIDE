# 单LED学习工程

Core/main → App_Init → 时钟/时基、BSP_LED、指示灯计时、注册一个任务 → 主循环Scheduler_Run → UpdateLed → IndicatorService_Update → BspLed_Toggle。

保留原协作调度器和时间实现；只有LED业务。无按键、串口、压力驱动、命令、状态机、系统诊断或演示负载。编译器运行库适配只是无输入输出设备的占位，不驱动串口。官方库文件不修改。

保留原始框架的基础层级，只添加一个LED模块。BSP/Peripheral暂时预留；其他外设和组件不提前创建模块目录，实际需要时再添加。
