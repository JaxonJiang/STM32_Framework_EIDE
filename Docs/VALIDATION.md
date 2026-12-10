# 单LED验证记录

2026-12-10。保留PC13低有效LED，每500ms翻转，LED任务每10ms检查；接线沿用修改前配置，未经实物确认。

- 已删除：UART收发和中断、KEY采样和消抖、Console、命令、状态机、系统监测、负载演示、CRC、RingBuffer、相关配置和无关测试。
- 保留：芯片启动与官方必要库、系统时钟、SysTick/DWT时基、原协作调度器、一个LED驱动和闪烁服务。
- 原有芯片与编译器目标保留；所有目标都只编译LED所需公共源码。GCC/AC5运行库适配不再连接串口；printf/scanf没有输入输出设备。
- 暂存版本经真实EIDE构建器验证：F103C8_GCC_Debug、F103ZE_GCC_Debug、F100_LD_VL_16K4K_GCC_Debug通过。
- 应用到原地址后再次实际验证：F103C8_GCC_Debug、F103ZE_GCC_Debug编译通过；PC测试8/8通过：5组时间测试、2组调度器测试和LED计时/回绕测试。
- 源码、包含目录、EIDE排除项、Keil路径及CMake入口一致性检查完成；保留库文件与修改前工程的哈希逐项一致；原来源清单部分哈希采用另一种换行格式，本次不修改官方库内容。
- AC5未实际编译；LED、晶振和下载未做实物验证。没有UART中断被启用；官方启动向量中仍保留USART等芯片固有的弱处理器条目，不能为删串口而破坏向量表。

修改前完整备份：E:/Learning/Exercises/Other_Data/.led_only_work/STM32_Framework_EIDE-main_before.zip。
暂存测试和构建日志：同目录stage/build。实际目标应用后的构建日志位于目标build。

## 目录说明修正

按用户明确要求，保留基础框架层级与已实现的LED模块，移除未实现功能的占位子目录。本次不修改任何C/H/汇编文件，不增加或删除编译输入。
