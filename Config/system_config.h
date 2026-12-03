/**************************************************************************
 * @Function name  : system_config.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 任务容量、缓冲及系统限制
 **************************************************************************/
#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H
#include "mcu_config.h"

#if FW_SMALL_MEMORY
/* 静态任务槽容量 */
#define SYSTEM_MAX_TASKS                  8U
/* 每路UART每个方向的字节容量 */
#define SYSTEM_UART_BUFFER_SIZE           64U
#else
/* 静态任务槽容量 */
#define SYSTEM_MAX_TASKS                  16U
/* 每路UART每个方向的字节容量 */
#define SYSTEM_UART_BUFFER_SIZE           256U
#endif
/* 32位毫秒半范围上限，用于区分回绕后的未来/到期关系，不能随意改成UINT32_MAX */
#define SYSTEM_MAX_INTERVAL_MS            0x7FFFFFFFUL
/* 每次时钟就绪等待的CPU轮询次数上限，不是已校准的ms延时 */
#define SYSTEM_CLOCK_STARTUP_LIMIT        1000000UL
/* 候选按键电平连续稳定的最低时间(ms)，不通过阻塞延时实现 */
#define SYSTEM_KEY_DEBOUNCE_MS            30U

#endif /* SYSTEM_CONFIG_H */
