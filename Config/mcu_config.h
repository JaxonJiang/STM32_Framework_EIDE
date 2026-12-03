/**************************************************************************
 * @Function name  : mcu_config.h
 * @Author         : Jaxon Jiang
 * @Description    : 目标主频、资源档位与板型配置
 **************************************************************************/
#ifndef MCU_CONFIG_H
#define MCU_CONFIG_H
#ifndef FW_SYSCLK_HZ
/* 目标内核主频(Hz) */
#define FW_SYSCLK_HZ 72000000U
#endif
#ifndef FW_SMALL_MEMORY
/* 静态资源档位：1采用小容量任务/串口配置，0采用普通配置 */
#define FW_SMALL_MEMORY 0
#endif
#ifndef FW_UART_INSTANCES
/* 本模板实际预留的UART实例数，范围1至3，不等于芯片全部UART外设数量 */
#define FW_UART_INSTANCES 3
#endif
#ifndef FW_BOARD_ATK
/* 板级示例选择：1保留原ATK接线，0采用通用示例 */
#define FW_BOARD_ATK 1
#endif
#if defined(HSE_VALUE) && (HSE_VALUE != 8000000U)
#error "Clock implementation requires 8MHz HSE; adapt system_clock.c before changing crystal"
#endif
#if (FW_SYSCLK_HZ != 24000000U) && (FW_SYSCLK_HZ != 36000000U) && \
    (FW_SYSCLK_HZ != 48000000U) && (FW_SYSCLK_HZ != 72000000U)
#error "Unsupported target system clock"
#endif
#if (FW_UART_INSTANCES < 1) || (FW_UART_INSTANCES > 3)
#error "UART instance count must be 1..3"
#endif
#endif /* MCU_CONFIG_H */
