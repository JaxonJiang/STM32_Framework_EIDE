/**************************************************************************
 * @Function name  : stm32f10x_it.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 中断入口声明
 **************************************************************************/
#ifndef STM32F10X_IT_H
#define STM32F10X_IT_H
/**
 * @brief: 转发1ms节拍
 * @return {NULL}
 */
void SysTick_Handler(void);
/**
 * @brief: 转发USART1中断
 * @return {NULL}
 */
void USART1_IRQHandler(void);
/**
 * @brief: 转发USART2中断
 * @return {NULL}
 */
void USART2_IRQHandler(void);
/**
 * @brief: 转发USART3中断
 * @return {NULL}
 */
void USART3_IRQHandler(void);
#endif /* STM32F10X_IT_H */
