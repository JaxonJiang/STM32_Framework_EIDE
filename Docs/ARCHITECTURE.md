# STM32F1 框架架构

本框架提供静态协作式调度、基础板级支持和示例应用。目标覆盖 Project/mcu_profiles.json 中的37种STM32F1配置，C99、SPL、裸机，无动态内存。四个发行工程可以独立使用，DUAL 是公共源码基准。

## 目录职责与依赖

| 目录 | 职责与依赖 |
|---|---|
| Core | main 与 IRQ 入口，调用 App、System 和必要的外设处理入口 |
| Platform | 官方 CMSIS/SPL、启动、系统时钟、时间硬件后端、运行库适配 |
| BSP/Peripheral | 按 UART、ADC、TIM、SPI、I2C 分目录；UART 内部管理队列、中断和可选 DMA |
| BSP/Board | board_config.h 统一资源配置；LED、KEY 各自分目录，Relay/RS485 保留接入位置 |
| Components | 标准类型、RingBuffer、CRC；仅依赖标准 C |
| System | 时间、调度、状态、诊断；不包含 BSP/Services/App |
| Services | 指示灯策略、Console；通过回调把命令交给 App，不包含 App 头文件 |
| App | 装配、产品命令、集中任务表、可关闭的负载演示 |
| Config | mcu_config.h 接收目标能力宏，系统容量、产品参数、版本；不定义业务对象 |
| Tests | 独立 PC 程序，不加入固件源码列表 |

允许 App 直接调用 BSP 或 System，不强制经过每一层。业务通过函数、配置结构体和只读/复制快照通信；禁止公开可写全局状态。

System 的 sys_time 调用 Platform 的 sys_time_port。PC 测试链接替身，不在业务中增加编译器判断。UART 队列仅由 UART 驱动拥有；ISR 与主循环访问时保存、屏蔽、恢复 PRIMASK。RingBuffer 本身不保证并发安全。

运行库重定向通过Platform/Compiler/stdio_port的读写回调调用输出接口；App在初始化时绑定UART适配。Platform不包含BSP头文件，避免平台与驱动相互依赖。

BSP 每个功能模块使用独立目录，文件名和公开接口保持不变。UART 多实例共用一个驱动；GPIO、DMA 不为目录对称而单独封装。ADC/TIM/SPI/I2C/Relay/RS485 当前仅预留目录与职责说明，尚无实现。

## 初始化流程

App_Init只组织阶段顺序：App_Context_Init → App_System_Init → App_Bsp_Init → App_Services_Init → App_Tasks_Init → App_InitComplete。分组函数均为app.c内部static函数；错误按位累计。时基或BSP失败跳过任务注册，仅时钟失败且其他资源可用时保留诊断任务，最终仍进入FAULT。

1. Reset_Handler 设置初始栈，调用 SystemInit 保持 HSI 和正确向量地址。
2. 初始化 C 数据段、BSS、运行库，进入 main。
3. App_Init 初始化状态机、调度器、应用命令队列。
4. 有界等待8MHz HSE与PLL；SYSCLK按目标选择F100=24MHz、F101=36MHz、F102=48MHz、F103/F105/F107=72MHz；48/72MHz时APB1分频为一半。
5. 根据实际 SystemCoreClock 配置一次 SysTick 与 DWT。
6. BSP 初始化 LED、按键、USART1，所有输出处于示例安全静态。
7. 初始化 Services，注册集中任务表，记录初始化错误。
8. 全部成功进入 IDLE；失败进入不可用运行命令解除的初始化 FAULT。
9. main 永久调用 Scheduler_Run，无产品分支。

HSE 失败仍可在 HSI 下显示故障并输出诊断。时间/BSP 失败不注册任务；错误状态保留，但不依赖失效资源继续诊断。重新初始化框架不是在线恢复机制，初始化故障需排除原因后复位。

芯片目标选择在工程配置和Platform内完成，App/System不按具体型号拆分。Platform/STM32F103是早期目录名，现承载共享F1时钟与DWT后端，保留路径避免破坏现有工程引用；没有增加新的软件层。Startup按8种密度/系列组织，每个固件只选择一份；Compiler仍只按实际编译器选择一份。

## 状态与输出

INIT 成功→IDLE；IDLE 收到启动且条件满足→RUNNING；RUNNING 收到停止→STOP；STOP 显式复位→IDLE。故障使状态进入 FAULT；清除原因后仍保持 FAULT，人工确认才到 IDLE，新的启动命令才能运行。

当前仅有 LED，没有危险执行器。SysState_IsRunPermitted 是未来运动服务的许可接口，不等于硬件安全措施。新增电机时必须实现输出关闭、通信失效处理及独立硬件安全路径，不能仅设置状态变量。

## 模块阅读顺序

Core/main.c → App/app.c → App/app_tasks.c → System/scheduler.c → System/sys_time.c → System/sys_state.c → BSP → Services → Tests。
