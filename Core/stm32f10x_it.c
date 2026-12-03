/**************************************************************************
 * @Function name  : stm32f10x_it.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 中断转发与CPU异常处理
 **************************************************************************/
#include "stm32f10x_it.h"
#include "sys_time.h"
#include "bsp_uart.h"
#include "stm32f10x.h"

/**
 * @brief: 转发1ms节拍
 * @return {NULL}
 */
void SysTick_Handler(void) { SysTime_TickISR(); }
/**
 * @brief: 转发USART1中断
 * @return {NULL}
 */
void USART1_IRQHandler(void) { BspUart_IrqHandler(BSP_UART_1); }
/**
 * @brief: 转发USART2中断
 * @return {NULL}
 */
void USART2_IRQHandler(void) { BspUart_IrqHandler(BSP_UART_2); }
/**
 * @brief: 转发USART3中断
 * @return {NULL}
 */
void USART3_IRQHandler(void) { BspUart_IrqHandler(BSP_UART_3); }

/* CPU 异常无可靠主循环上下文；停止执行。实际执行器须另有硬件安全路径。 */
/**
 * @brief: 屏蔽中断并终止业务
 * @return {NULL} 不返回
 * @note: 不保证执行器物理关闭，需独立安全路径
 */
void HardFault_Handler(void) { __disable_irq(); for (;;) { __WFI(); } }
/**
 * @brief: 转发内存管理异常
 * @return {NULL} 不返回
 */
void MemManage_Handler(void) { HardFault_Handler(); }
/**
 * @brief: 转发总线异常
 * @return {NULL} 不返回
 */
void BusFault_Handler(void) { HardFault_Handler(); }
/**
 * @brief: 转发用法异常
 * @return {NULL} 不返回
 */
void UsageFault_Handler(void) { HardFault_Handler(); }
/**
 * @brief: 转发不可屏蔽中断
 * @return {NULL} 不返回
 */
void NMI_Handler(void) { HardFault_Handler(); }
