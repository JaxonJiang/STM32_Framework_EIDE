/**************************************************************************
 * @Function name  : compiler_port.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 编译器识别与临界区操作
 **************************************************************************/
#ifndef COMPILER_PORT_H
#define COMPILER_PORT_H

#if defined(__CC_ARM)
/* 构建时识别到ARM Compiler 5 */
#define FW_COMPILER_AC5 1
#elif defined(__GNUC__) && !defined(__clang__)
/* 构建时识别到GNU C */
#define FW_COMPILER_GCC 1
#else
#error "Only ARM GCC and Keil ARM Compiler 5 are supported."
#endif

#include "stm32f10x.h"

/* 保存并恢复原中断状态，允许在已经屏蔽中断的上下文中使用。 */
/**
 * @brief: 保存PRIMASK并屏蔽中断
 * @return {uint32_t} 原PRIMASK
 * @note: 与ExitCritical成对；不屏蔽NMI/HardFault
 */
static __INLINE uint32_t Compiler_EnterCritical(void)
{
    uint32_t previous = __get_PRIMASK();
    __disable_irq();
    __DMB();
    return previous;
}

/**
 * @brief: 恢复原PRIMASK
 * @param {uint32_t} previous 进入临界区前的PRIMASK
 * @return {NULL}
 * @note: 恢复原值，不能无条件开中断
 */
static __INLINE void Compiler_ExitCritical(uint32_t previous)
{
    __DMB();
    __set_PRIMASK(previous);
}
#endif /* COMPILER_PORT_H */
