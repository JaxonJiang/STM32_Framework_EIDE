# 模块接入

## 通用步骤

1. 先按职责选择 BSP、Devices、Components、Services 或 App，不按引脚名称划分业务。
2. 定义最小公开接口、输入范围、状态所有权、失败行为，内部对象 static。
3. 在对应工程构建入口添加源码及必要包含路径；多个版本通过DUAL基准同步。
4. 需要周期推进的模块增加 Update 接口，在 app_tasks.c 集中任务表添加记录。纯计算函数、初始化函数、中断处理无需注册任务。
5. 添加必要PC测试、板级资源说明与硬件待验证项。

## LED 示例

引脚和有效电平放 BSP/Board/board_config.h。bsp_led 仅做初始化、逻辑亮灭、读取和翻转，不能加入故障快闪等业务。

Services/Indicators 根据系统状态和 now_ms 决定闪烁。App 注册10ms指示任务；新增第三路LED时扩展ID和硬件表、初始化时钟，并检查索引范围，不修改调度器。

## 蓝牙设备示例

仅透传字节且无设备命令时，可以先直接使用 UART，不强行创建空设备驱动。有AT指令、配置或帧协议时添加 Devices/Bluetooth/bluetooth_xxx.c/.h。

建议接口 Bluetooth_Init(config)、Bluetooth_RequestConfigure(...)、Bluetooth_Update(now_ms)、Bluetooth_Read(...)。配置携带选定UART实例，驱动状态包含发送、等待应答、超时，调用均立即返回。

App 初始化 UART2 后把实例交给蓝牙驱动；蓝牙独占读取该队列。产品命令含义在 Services/App，不在UART ISR中解析。需要轮询时注册一个任务，参数和超时通过配置传入，不更改 scheduler.c 或 main.c。

## PID 组件示例

有实际闭环需求时添加 Components/PID/pid.c/.h，接口可为 Pid_Init(state, config)、Pid_Update(state, target, measured, dt_s, output)。所有状态由调用者提供，无MCU头文件、不读系统时间、不操作PWM。

对 dt_s<=0、积分限幅、输出限幅、复位和饱和行为明确规定；PC先验证阶跃、饱和与复位。运动服务读取传感器、传入dt和调用PID，再检查运行许可并调用执行器。PID本身无需注册任务，运动服务的周期入口才需要。

## RS485 电机接入

先取得实际设备手册，确认厂家协议或Modbus、地址、单位、校验、时序、停止语义和故障行为。RS485仅为物理接口，不能据此生成电机寄存器表。

板级方向控制归 BSP/Board，MCU UART/DMA归 BSP/Peripheral，设备协议归Devices，启停和运行许可归Services/Motion，用户模式归App。共享总线时再增加事务仲裁，不让多个驱动同时消费同一UART队列。

## 构建接入

EIDE：把.c加入相应虚拟分组，各芯片目标保持一致的公共源码，确认不会同时编译两份启动文件或两份重定向。发行包维护时同时更新 Project/sources.json，生成各目标配置并同步副本；独立工程在EIDE中维护文件选择即可。

GCC：在 CMakeLists.txt 的目标源码和包含路径中添加。Keil：在两个目标对应分组添加文件及包含路径。

发行维护工具会重新生成构建清单，因此修改DUAL后应先运行 tools/setup_projects.mjs、tools/build_integrations.mjs，再同步发行版；只想独立开发某个副本时直接维护它自己的构建配置，不运行同步脚本。

## BSP 模块目录

已实现：BSP/Peripheral/UART、BSP/Board/LED、BSP/Board/KEY。按键过滤器与按键驱动放在同一个 KEY 目录。board_config.h 仍位于 BSP/Board。

预留：Peripheral 下的 ADC/TIM/SPI/I2C、Board 下的 Relay/RS485，仅有 README.md，不能直接调用尚未实现的接口。

新增模块时，在对应功能目录放置 .c/.h；把 .c 加入当前构建目标，并把头文件所在目录加入包含路径。保留 #include "bsp_uart.h" 这类模块名引用，无需把路径写进调用代码。EIDE 的虚拟目录应与磁盘一致；Keil 使用 BSP_UART、BSP_LED、BSP_KEY 分组。
