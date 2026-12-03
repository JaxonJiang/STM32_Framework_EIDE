# STM32F1 芯片目标与切换方法

保留旧 EIDE 全部34种F1容量配置，并额外提供F103C8、F103RB、F103ZE明确型号入口，共37个芯片配置。容量配置不等于穷举所有封装和温度等级；选用时仍需核对完整料号。

## EIDE：选择后重新构建

1. 打开本工程根目录 stm32_framework.code-workspace。若工程已开着，重新载入工作区以读取新增目标。
2. 在 EIDE 项目根节点的目标切换入口选择芯片与编译器，例如 F103C8_GCC_Debug。
3. 执行“重新构建 / Rebuild”。无需手动改芯片宏、启动文件或链接脚本。
4. 产物在 build/F103C8_GCC_Debug；切换到其他目标后输出目录也随之改变。
5. 需要在线调试时，在 VSCode“运行和调试”下拉框中选择同一芯片、同一模式的入口。该下拉框不会自动跟随 EIDE 目标。

例如 F103C8_GCC_Debug 对应 STM32F103C8T6；F103RB_GCC_Debug 对应 STM32F103RBT6；F103ZE_GCC_Debug 对应 STM32F103ZET6。其他型号可选同系列、同Flash/RAM的容量配置；封装引脚另在 board_config.h 中确认。

每个芯片有 GCC_Debug、GCC_Release、AC5_Debug、AC5_Release 共4个组合，合计148个EIDE目标。Debug/Release使用相同业务源码；差异是编译优化和调试符号，不是手动注释代码。GCC Debug为O0、Release为Os；AC5 Debug为O0、Release为O2。AC5需安装合法可用的ARM Compiler 5。

## 切换时自动绑定的内容

| 内容 | 所在位置 |
|---|---|
| 芯片密度宏、HSE、目标主频、板型和容量开关 | EIDE / MDK / CMake 各目标定义 |
| 正确的中断向量与启动格式 | Platform/Startup/GCC 或 Keil |
| Flash / SRAM 上限 | Project/GCC/*.ld 或 Project/Keil/*.sct |
| PLL、APB1和Flash等待周期 | Platform/STM32F103/system_clock.c |
| 缓冲和任务容量 | Config/mcu_config.h、system_config.h |
| 板级示例选择、引脚和电平 | BSP/Board/board_config.h |
| 独立构建目录 | build/<目标名> |

Platform/STM32F103沿用已有目录名，当前代码供这些F1目标共用；芯片目标没有引入新的业务层。LD/MD/HD/XL/CL及其VL启动文件只是不同芯片的候选文件，每个目标实际编译一份。

## 芯片配置清单

Flash/RAM单位为KiB，主频单位为MHz。UART列是本模板预留实例数，不代表芯片外设总数；默认仅初始化USART1。小容量配置保守地只预留一条串口。

| 目标前缀 | 芯片宏后缀 | Flash / RAM | 主频 | UART | 板级示例 |
|---|---|---:|---:|---:|---|
| F103ZE | HD | 512 / 64 | 72 | 3 | ATK |
| F103C8 | MD | 64 / 20 | 72 | 3 | 通用 |
| F103RB | MD | 128 / 20 | 72 | 3 | 通用 |
| F100_HD_VL_256K24K | HD_VL | 256 / 24 | 24 | 3 | 通用 |
| F100_HD_VL_384K32K | HD_VL | 384 / 32 | 24 | 3 | 通用 |
| F100_HD_VL_512K32K | HD_VL | 512 / 32 | 24 | 3 | 通用 |
| F100_LD_VL_16K4K | LD_VL | 16 / 4 | 24 | 1 | 通用 |
| F100_LD_VL_32K4K | LD_VL | 32 / 4 | 24 | 1 | 通用 |
| F100_MD_VL_128K8K | MD_VL | 128 / 8 | 24 | 1 | 通用 |
| F100_MD_VL_64K8K | MD_VL | 64 / 8 | 24 | 1 | 通用 |
| F101_HD_256K32K | HD | 256 / 32 | 36 | 3 | 通用 |
| F101_HD_384K48K | HD | 384 / 48 | 36 | 3 | 通用 |
| F101_HD_512K48K | HD | 512 / 48 | 36 | 3 | 通用 |
| F101_LD_16K4K | LD | 16 / 4 | 36 | 1 | 通用 |
| F101_LD_32K6K | LD | 32 / 6 | 36 | 1 | 通用 |
| F101_MD_128K16K | MD | 128 / 16 | 36 | 3 | 通用 |
| F101_MD_64K10K | MD | 64 / 10 | 36 | 1 | 通用 |
| F101_XL_1M80K | XL | 1024 / 80 | 36 | 3 | 通用 |
| F101_XL_768K80K | XL | 768 / 80 | 36 | 3 | 通用 |
| F102_LD_16K4K | LD | 16 / 4 | 48 | 1 | 通用 |
| F102_LD_32K6K | LD | 32 / 6 | 48 | 1 | 通用 |
| F102_MD_128K16K | MD | 128 / 16 | 48 | 3 | 通用 |
| F102_MD_64K10K | MD | 64 / 10 | 48 | 1 | 通用 |
| F103_HD_256K48K | HD | 256 / 48 | 72 | 3 | 通用 |
| F103_HD_384K64K | HD | 384 / 64 | 72 | 3 | 通用 |
| F103_HD_512K64K | HD | 512 / 64 | 72 | 3 | 通用 |
| F103_LD_16K6K | LD | 16 / 6 | 72 | 1 | 通用 |
| F103_LD_32K10K | LD | 32 / 10 | 72 | 1 | 通用 |
| F103_MD_128K20K | MD | 128 / 20 | 72 | 3 | 通用 |
| F103_MD_64K20K | MD | 64 / 20 | 72 | 3 | 通用 |
| F103_XL_1M96K | XL | 1024 / 96 | 72 | 3 | 通用 |
| F103_XL_768K96K | XL | 768 / 96 | 72 | 3 | 通用 |
| F105_CL_128K64K | CL | 128 / 64 | 72 | 3 | 通用 |
| F105_CL_256K64K | CL | 256 / 64 | 72 | 3 | 通用 |
| F105_CL_64K64K | CL | 64 / 64 | 72 | 3 | 通用 |
| F107_CL_128K64K | CL | 128 / 64 | 72 | 3 | 通用 |
| F107_CL_256K64K | CL | 256 / 64 | 72 | 3 | 通用 |

小内存目标（RAM≤10KiB）使用8个任务槽、每路RX/TX各64字节、1路UART、GNU栈预留1KiB。其他目标使用16个任务槽、RX/TX各256字节、3路UART、GNU栈预留4KiB。AC5保持官方启动文件的1KiB栈和512字节堆声明；框架不使用动态内存。所有这些都是静态布局，栈的实际高水位尚未上板测量。

## 一次性板级确认

切换目标可以切换芯片构建参数，不能获知实际PCB接线。所有目标假定8MHz外部晶振；当前时钟实现会拒绝其他HSE_VALUE，换晶振必须配套修改时钟实现。F103ZE保留PB5/PE5 LED、PA0/PE4/PE3按键；其他目标为PC13低有效LED、PA0高有效KEY0、USART1 PA9/PA10的通用示例。BOARD_CONFIG_CONFIRMED仍为0。

实际板子首次接入时核对封装引脚、LED限流/驱动方式、按键电平、晶振、电源、UART电平及调试接口。通用板未配置KEY_UP/KEY1或LED1；读取不存在的按键返回false，操作不存在的LED返回false。需要多块板共用同一芯片时，再按真实板型扩展board_config，不把芯片型号当成PCB型号。

## GCC / Keil 入口

GCC与兼容版在工程根目录执行：

    cmake --preset F103C8_Debug
    cmake --build --preset F103C8_Debug

其他目标使用清单前缀加_Debug或_Release。原Debug/Release预设保留，默认芯片仍是F103ZE。Keil专用版的CMake只用于HostTests。

Keil与兼容版打开 Project/Keil/stm32_framework.uvprojx，切换到例如 F103C8_AC5_Debug，再重新构建，共74个AC5目标。调试器、Flash下载算法仍需按实际安装和硬件配置；模板不自动烧录。

## 验证范围与后续扩展

结果见 MULTI_MCU_REPORT.md。GCC编译、PC测试和配置检查不能代替实物验证，AC5未实际构建。这里只适配F1平台；F0/F4等系列必须更换设备库、启动、时钟和外设实现，不能简单复制一个F1目标改名。USB、CAN、以太网等专用外设未实现，新增时需另配外设时钟和协议栈。

芯片容量和频率依据旧目标清单及ST官方资料核对：
- [STM32F1系列](https://www.st.com/en/microcontrollers-microprocessors/stm32f1-series.html)
- [F100高密度](https://www.st.com/resource/en/datasheet/stm32f100ze.pdf)
- [F101中密度](https://www.st.com/resource/en/datasheet/stm32f101c8.pdf)、[F101超大容量](https://www.st.com/resource/en/datasheet/stm32f101zf.pdf)
- [F102低密度](https://www.st.com/resource/en/datasheet/stm32f102c4.pdf)、[F102中密度](https://www.st.com/resource/en/datasheet/stm32f102cb.pdf)
- [F103C8](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf)、[F103ZE](https://www.st.com/resource/en/datasheet/stm32f103ze.pdf)
- [F105/F107连接型](https://www.st.com/resource/en/datasheet/stm32f105rc.pdf)
