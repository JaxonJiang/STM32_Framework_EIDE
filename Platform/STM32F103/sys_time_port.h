/**************************************************************************
 * @Function name  : sys_time_port.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 时基硬件适配接口
 **************************************************************************/
#ifndef SYS_TIME_PORT_H
#define SYS_TIME_PORT_H
#include "fw_types.h"

/**
 * @brief: 硬件时基初始化
 * @param {uint32_t} core_clock_hz 实际内核频率(Hz)，至少1MHz且为1MHz整数倍
 * @return {bool} true成功；false时基被占用或硬件配置失败
 * @note: 不覆盖已启用的SysTick
 */
bool SysTimePort_Init(uint32_t core_clock_hz);
/**
 * @brief: 读取DWT计数
 * @return {uint32_t} 32位周期计数
 * @note: 受回绕与调试暂停影响
 */
uint32_t SysTimePort_GetCycles(void);
#endif /* SYS_TIME_PORT_H */
