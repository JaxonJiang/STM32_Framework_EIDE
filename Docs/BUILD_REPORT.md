# 构建与测试报告

本文件保留首次F103ZE基线的验证记录；多芯片扩展后的最新结果以 MULTI_MCU_REPORT.md 为准。原“四目标”“10项PC测试”等数量属于当时的基线。

验证日期：2026-12-02。所有结果来自本次实际命令执行；日志在顶层build/validation，未自动下载固件或操作硬件。

## 已实现功能与设计

四套独立工程已生成；DUAL是公共源码基准。System不反向依赖业务，编译器差异集中于Platform，运行库通过初始化回调绑定UART。main仅初始化和调度，任务入口集中于app_tasks。

实现统一毫秒时基、有界时钟启动与HSI故障回退、静态调度/启停/回绕/迟到跳过/运行统计、系统状态与故障锁定、UART/LED/非阻塞按键、CRC/RingBuffer、分批诊断和演示任务。

## GCC 固件构建

Arm GNU Toolchain 15.2.Rel1，GCC15.2.1。C99，Cortex-M3、Thumb、soft ABI。

| 目标 | 结果 | Flash占用 | RAM布局占用 |
|---|---|---|---|
| DUAL_Debug_build | 通过 | 7888 B | 7232 B |
| DUAL_Release_build | 通过 | 7104 B | 7232 B |
| GCC_Debug_build | 通过 | 7888 B | 7232 B |
| GCC_Release_build | 通过 | 7104 B | 7232 B |
| EIDE_F103ZE_GCC_Debug | 通过 | 11612 B | 7224 B |
| EIDE_F103ZE_GCC_Release | 通过 | 7104 B | 7232 B |

RAM布局占用包含GNU链接脚本的4KiB栈空间预留，不是实测峰值栈使用量。CMake Debug为Og，EIDE Debug为O0，因此两者占用不同；Release使用尺寸优化。

上述最终固件构建日志无warning/error。ELF、HEX、BIN、MAP均生成于各目标独立build目录。

## EIDE 验证

使用EIDE3.27.2的真实unify_builder3.11.1及arm.gcc模型，不调用CMake。实际执行GCC Debug→Release→Debug的强制重建，均通过；每个目标选择一份启动和一份重定向，产物相互隔离。

四个目标的源路径、排除项、宏和链接选择均检查；AC5目标仅完成配置检查，没有实际编译。没有把命令行构建当成VSCode界面操作、下载或在线调试验证。

本次沙箱不允许构建器将工作目录切到扩展安装目录，因此只将构建器副本放在可写build目录运行；模型和YAML解析器仍使用安装的EIDE版本。未修改扩展安装。

## PC 自动测试

Windows本机GCC16.2.0，使用-Wall -Wextra -Werror -pedantic。四个发行工程分别构建并执行10项CTest，均为10/10通过，共40次测试执行。

覆盖：RingBuffer满空与反复回绕、CRC标准向量、系统时间初始化和超时回绕、调度参数/容量/顺序/启停/相位/迟到/执行耗时/回调修改限制、状态机、按键过滤、Console部分写入与拥塞、连续命令及三种初始化失败路径。

模拟时间和硬件替身不证明实际寄存器、引脚、串口电气特性或真实中断时序正确。

## 源码与配置检查

四版公共C/H一致；所有目录包括预留目录存在；目标源码解析不存在多份启动/重定向；项目配置无个人绝对路径；自有代码包含方向通过分层约束检查。

六个CMSIS头文件和LICENSE与Arm官方5.9.0 tag的Git blob ID逐字节一致。SPL、设备定义和ARMASM启动与复制来源的SHA256一致；详见Platform/vendor_manifest.json。

Keil uvprojx经过XML解析与源文件/包含路径检查，包含两个AC5目标、C99和512KB/64KB内存布局。配置检查不等于AC5编译通过。

## 未完成验证和已知风险

- 当前环境未发现可用合法AC5编译器；Keil版、兼容版AC5和EIDE AC5目标均未实际编译。需配置工具链后完成验收。
- ATK风格PB5/PE5 LED、PA0/PE4/PE3按键、USART1和8MHz HSE未经原理图及实物核对。
- 未验证实物上电、DWT统计精度、栈峰值、串口拥塞和错误恢复波形。AC5原始启动栈1KiB，与GNU4KiB预留不同，需实际测量并按需要使用项目自有启动文件调整。
- 无DMA收发、真实RS485电机协议、蓝牙驱动、PID闭环及危险执行器安全实现，这些是后续范围，不以空白源码冒充完成。
- 协作式调度不能抢占死循环任务；CPU异常采用终止路径。未来危险输出必须有独立硬件安全机制。
- 新增业务运行时换时钟不受支持；DWT单次测量需小于一次32位周期回绕，毫秒调度观察间隔需小于半计数范围。

## 使用与源码阅读

EIDE打开stm32_framework.code-workspace；GCC使用CMake预设；Keil打开Project/Keil/stm32_framework.uvprojx。工具链操作见Docs/TOOLCHAIN_GUIDE.md。

源码顺序：Core/main.c → App/app.c → App/app_tasks.c → System/scheduler.c → sys_time.c → sys_state.c → BSP → Services → Tests。

新增周期模块：确定职责与公开接口，加入对应构建清单，在app_tasks集中表注册，补充必要测试。LED、蓝牙和PID的完整接入步骤见Docs/MODULE_GUIDE.md。

## EIDE 目录显示修正（2026-12-02）

EIDE虚拟树已改为磁盘架构层级，显示全部C/H、配置、文档和测试目录；Compiler及Startup归回Platform。显示项与编译项分开管理，四个目标原有29个编译输入及其他目标参数保持不变。GCC Debug与Release实际重新构建通过，最新占用分别为Flash11616/RAM7232字节、Flash7104/RAM7232字节。AC5仍仅完成配置和文件选择检查；VSCode实际刷新后的渲染未通过自动化界面验证。
