/**************************************************************************
 * @Function name  : stm32f10x_conf.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : SPL头文件与断言配置
 **************************************************************************/
#ifndef STM32F10X_CONF_H
#define STM32F10X_CONF_H
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_flash.h"
#include "misc.h"
/* 关闭SPL断言；expression不求值 */
#define assert_param(expression) ((void)0)
#endif /* STM32F10X_CONF_H */
