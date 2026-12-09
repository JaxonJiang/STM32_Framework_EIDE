发行版本：EIDE。公共功能与DUAL相同，入口差异见Docs/TOOLCHAIN_GUIDE.md。

# STM32F1 裸机通用框架 V1.0

支持旧 EIDE 全部 34 种 F1 容量配置，另有 F103C8、F103RB、F103ZE 共 37 个芯片入口；SPL、C99，静态非抢占协作式调度，无RTOS和动态内存。此目录是DUAL公共源码基准；其他发行版可以独立复制，不跨目录引用源码。

## 开始使用

上传或归档前可双击根目录 `clean_project.cmd` 清理编译产物，保留源码和EIDE配置；预览与清理范围见 [Docs/CLEANUP.md](Docs/CLEANUP.md)。

先阅读 Docs/MCU_TARGETS.md 选择芯片，再阅读 Docs/BOARD_PORTING.md 核对 board_config.h。所有目标使用同一套 PC13 LED、PA0 KEY0、USART1 接线示例；8MHz HSE及接线均须核对实物，切换芯片目标不会更改接线。

- GCC：例如 cmake --preset F103C8_Debug，然后 cmake --build --preset F103C8_Debug。原 Debug/Release 入口默认仍是 F103ZE。
- Keil：打开Project/Keil/stm32_framework.uvprojx，选择AC5目标。
- EIDE独立发行版：打开根目录stm32_framework.code-workspace，切换到所需目标，例如 F103C8_GCC_Debug，再重新构建。共有148个目标。
- PC测试：cmake --preset HostTests，构建后ctest --preset HostTests。

完整命令和环境设置见Docs/TOOLCHAIN_GUIDE.md。官方库已经随工程提供，不需要构建时联网。

## 示例行为

LED正常每500ms翻转，FAULT每100ms翻转。KEY0按下后在IDLE→RUNNING→STOP→IDLE之间切换，STOP回到IDLE后需再次操作才启动。

串口默认115200、8N1，输入单字符命令，可附带CR/LF：

| 输入 | 含义 |
|---|---|
| ? 或 i | 请求系统及逐任务统计 |
| s | 从IDLE启动 |
| x | 从RUNNING停止 |
| r | STOP复位到IDLE |
| f | 注入演示故障 |
| c | 清除演示故障并人工确认，返回IDLE，不自动启动 |
| l | 请求一次有界负载，仅APP_DEMO_ENABLE=1时有效 |

命令队列容量8，100ms应用任务有界处理。队列满/未知字符计入cmd_reject；诊断拥塞不等待，未完成的行保留偏移，重叠报告请求计入reports_lost。初始化故障不能用c解除。

## 阅读与扩展

从Core/main.c、App/app.c和App/app_tasks.c开始，再读System/scheduler.c、sys_time.c、sys_state.c，最后读BSP和Services。新增模块方法与LED/蓝牙/PID示例见Docs/MODULE_GUIDE.md。

新增周期任务主要修改app_tasks.c；构建入口需要加入新源文件，不修改main或scheduler。完整目录清单见Docs/DIRECTORY_TREE.txt。

## 边界

当前没有真实电机协议、DMA、PID闭环或危险执行器安全路径。AC5、真实引脚/时序的验证状态见Docs/BUILD_REPORT.md。CPU异常采用停止路径，不保证能安全关闭未来执行器。不得将PC测试通过等同于硬件验收。
