# STM32F1 多芯片扩展与验证报告

日期：2026-12-02。更新的是DUAL、GCC、KEIL、EIDE四个正式发行目录；原有学习工程及单独的EIDE_C8副本未修改。

安装状态：完整148目标配置蓝图和源码已完成，但活动.eide/eide.yml在写入核对通过后，又多次被外部恢复为旧4目标版本，当前稳定载入尚未完成。需要关闭旧VSCode/EIDE工程窗口后恢复配置并再次核对；未将此问题标记为已解决。

## 交付与使用

旧EIDE全部34种F1容量配置，加上明确的F103C8、F103RB、F103ZE入口，共37种配置。覆盖F100/F101/F102/F103/F105/F107；这不是穷举所有完整料号和PCB板型。EIDE共有148个目标，Keil共有74个AC5目标，GCC/CMake共有74个命名芯片预设，另保留原F103ZE Debug/Release别名和HostTests。

打开EIDE版根目录的stm32_framework.code-workspace，选择匹配芯片的目标并重新构建即可；例如F103C8_GCC_Debug。选择目标自动绑定芯片宏、启动、Flash/RAM、PLL主频、内存容量配置和板级示例选择。实际板卡接线及8MHz HSE仍需一次性确认。步骤与完整表见MCU_TARGETS.md。

## 实现与架构

- 主循环、业务接口与分层保持一致；芯片差异集中于工程定义、Platform和板级配置。
- 8种启动密度/系列均提供独立候选文件；ST ARMASM原文件不修改，GNU向量顺序逐项核对。每个固件只编译一份启动和一份编译器重定向。
- 每种配置具有独立GNU链接脚本和AC5 scatter，明确实际Flash/SRAM上限；GNU初始SP由所选SRAM顶端生成。
- F100/F101/F102分别采用24/36/48MHz，F103/F105/F107采用72MHz，均基于8MHz HSE；对应APB1及Flash等待周期随目标配置。HSE失败仍按既有机制进入初始化故障。
- 小内存目标采用8任务槽、1路UART、64字节RX/TX缓冲和GNU 1KiB栈预留；普通目标为16槽、3路UART、256字节缓冲和4KiB栈预留。默认均只初始化USART1。
- F103ZE保留ATK示例，其他目标使用PC13 LED/PA0 KEY0通用示例，避免沿用GPIOE。示例电平和电路没有实物确认。
- EIDE视图保留完整目录和头文件；文件显示与参与编译分别处理，Tests和非目标启动文件均排除。

## 实际验证结果

| 验证 | 结果 |
|---|---|
| 原生EIDE GCC：37配置×Debug/Release | 74/74干净构建通过，无编译warning |
| EIDE切回C8、小容量F100、ZE再构建 | 3/3通过，输出目录独立 |
| ELF初始SP与所选SRAM顶端 | 全部77次通过 |
| DUAL/GCC原Debug/Release入口 | 4次固件构建通过 |
| DUAL/GCC新增预设抽样 | 每版6个，共12次固件构建通过 |
| PC测试 | 四版分别15/15通过，共60次测试执行 |
| 芯片配置、向量、内存及工程选择 | 完整配置写入后检查通过；活动文件随后被外部覆盖，持久化待确认 |
| 公共C/H一致、官方库哈希和层级依赖 | verify_variants检查通过 |
| EIDE完整目录与各目标编译输入 | 首次安装检查通过；当前活动视图因外部覆盖未保持 |
| AC5实际编译 | 未执行：没有可用AC5编译器 |
| 实物启动、烧录、调试和电气时序 | 未执行 |

原生构建使用EIDE3.27.2的unify_builder及arm.gcc模型、Arm GCC15.2.1，未调用CMake替代EIDE。长批次使用固定EIDE配置快照，防止编辑器在构建中保存旧配置；快照和逐目标日志位于发行包build/multi_mcu，results.json列出全部77次构建。CMake抽样和最终PC日志在build/multi_mcu_cmake；早期F103ZE入口日志在build/validation。

PC测试新增小容量调度边界，以及8/24/36/48MHz时间换算、幂等和回绕；原72MHz、组件、状态、按键过滤和应用故障测试继续运行。PC替身不验证真实寄存器、PLL锁定、时钟精度或电气连接。

部分实测链接布局如下，RAM含链接脚本栈预留，不是实测栈峰值：

| EIDE目标 | Flash布局占用 | RAM布局占用 | 结果 |
|---|---:|---:|---|
| F103ZE_GCC_Debug | 11664 B | 7232 B | 通过 |
| F103C8_GCC_Debug | 11588 B | 7232 B | 通过 |
| F103RB_GCC_Release | 7024 B | 7232 B | 通过 |
| F100_LD_VL_16K4K_GCC_Debug | 11524 B | 2128 B | 通过 |
| F101_MD_128K16K_GCC_Debug | 11588 B | 7232 B | 通过 |
| F102_MD_128K16K_GCC_Debug | 11588 B | 7232 B | 通过 |
| F107_CL_256K64K_GCC_Release | 7176 B | 7232 B | 通过 |

## 当前限制与使用注意

1. AC5仅完成工程配置和源文件选择检查，没有编译、许可证或硬件运行结果。Keil的调试器/Flash下载算法需按实际环境设置。
2. 所有板级引脚和8MHz HSE均为示例；GPIO端口可编译不等于该封装或PCB已接出。BOARD_CONFIG_CONFIRMED仍为0。
3. 容量较小的目标后续增加模块时必须重新检查Flash/RAM及实际栈余量，不能直接套用大容量缓冲配置。
4. 本阶段未实现USB、CAN、以太网、DMA或完整电机协议；这些外设的专用时钟/驱动不随芯片选择自动实现。
5. VSCode调试入口需另选与EIDE构建目标相匹配的芯片和模式，未验证在线调试。
6. 实施中观察到活动.eide/eide.yml被外部写回旧的4目标版本。应先保存代码并关闭旧工程窗口，再重新打开更新后的工作区；若仍是4目标，关闭窗口后在工程根目录执行下面的恢复命令。完整148目标配置同时保存在Project/EIDE/eide_config.yml，避免丢失。

    Copy-Item -LiteralPath Project/EIDE/eide_config.yml -Destination .eide/eide.yml

该命令恢复本次模板配置；若之后自行修改过编译选项，应先备份.eide/eide.yml。没有终止用户的编辑器进程，也没有自动烧录。

## 阅读顺序与新增模块

芯片移植先读MCU_TARGETS.md→BOARD_PORTING.md→Project/mcu_profiles.json→Config/mcu_config.h→Platform/STM32F103/system_clock.c；业务开发仍从Core/main.c→App/app.c→App/app_tasks.c→System→BSP→Services阅读。

新周期任务仍注册到App/app_tasks.c；新源码加入构建源表及相应工程，不改main或scheduler。新增LED、蓝牙、PID与RS485电机的职责划分见MODULE_GUIDE.md；没有真实协议的设备继续只保留说明。
