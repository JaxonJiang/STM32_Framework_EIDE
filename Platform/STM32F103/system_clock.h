/**************************************************************************
 * @Function name  : system_clock.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 时钟初始化与频率接口
 **************************************************************************/
#ifndef SYSTEM_CLOCK_H
#define SYSTEM_CLOCK_H
#include "fw_types.h"

/**
 * @brief: 系统时钟初始化
 * @return {bool} true目标时钟就绪；false启动失败
 * @note: 8MHz HSE；等待上限为轮询次数
 */
bool SystemClock_Init(void);
/**
 * @brief: 读取实际内核频率
 * @return {uint32_t} 内核频率(Hz)
 */
uint32_t SystemClock_GetHz(void);
#endif /* SYSTEM_CLOCK_H */
