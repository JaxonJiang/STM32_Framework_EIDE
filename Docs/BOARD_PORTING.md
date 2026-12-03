# 板卡移植

当前 board_config.h 提供 ATK 和通用两套未确认示例，BOARD_CONFIG_CONFIRMED=0。该宏仅记录确认状态，不阻止编译，也不能替代原理图核对。目标清单、切换步骤和各芯片容量见 MCU_TARGETS.md。

| 资源 | 示例 |
|---|---|
| MCU | 构建目标自动选择，见 Project/mcu_profiles.json |
| 时钟 | HSE 8MHz；F100=24MHz、F101=36MHz、F102=48MHz、F103/F105/F107=72MHz；48/72MHz时APB1除以2 |
| F103ZE LED0/LED1 | PB5 / PE5，低有效 |
| F103ZE KEY_UP | PA0，高有效、下拉 |
| F103ZE KEY0/KEY1 | PE4 / PE3，低有效、上拉 |
| 其余目标 LED0 | PC13低有效，推挽2MHz；必须确认实际LED电路及PC13电流限制 |
| 其余目标 KEY0 | PA0高有效、下拉；未配置KEY_UP/KEY1 |
| UART1 | PA9 TX / PA10 RX，115200、8N1 |
| UART2（未默认初始化） | PA2 TX / PA3 RX |
| UART3（未默认初始化） | PB10 TX / PB11 RX |
| SysTick | 统一1ms时基，仅 sys_time_port 配置 |
| DWT | 任务耗时测量，不作为外设资源占用 |

换板依次核对封装、供电、晶振、引脚复用、有效电平、UART电平与调试接口，修改 board_config.h。系统时钟支持8MHz HSE及目标指定的24/36/48/72MHz配置，失败保留8MHz HSI；换晶振必须同步修改 system_clock.c，不可只修改 HSE_VALUE。业务代码使用统一时间接口，不写死72MHz换算。

启动等待采用有限CPU轮询次数，不宣称为校准毫秒超时。HSE/PLL失败保留实际时钟并记录初始化故障；时基失败不继续调度。

增加定时器、DMA或总线时维护资源表，明确单一所有者。不同外设共享DMA通道不可同时启动。不要为了GPIO时钟使能重复封装 SPL。

UART当前只支持无重映射、8N1配置。不同串口的GPIO、波特率、队列、状态和中断各自独立；上层每路接收队列只能有明确消费者。小内存目标只预留USART1，其他目标预留USART1/2/3；默认均仅初始化USART1。

UART RX满丢弃新字节并统计；错误字节丢弃并统计；TX返回实际接受长度。后续引入RS485时，应等待USART TC确认物理发送完成再切方向，DMA完成不能替代TC。

V1.0没有实际执行器安全输出、通信看门狗或急停电路。接入电机前需完成独立风险分析和硬件安全设计。
