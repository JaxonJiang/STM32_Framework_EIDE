/**************************************************************************
 * @Function name  : sys_time.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 毫秒时间与超时接口
 **************************************************************************/
#ifndef SYS_TIME_H
#define SYS_TIME_H
#include "fw_types.h"

/**
 * @brief: 系统时基初始化
 * @param {uint32_t} core_clock_hz 实际内核频率(Hz)，至少1MHz且为1MHz整数倍
 * @return {bool} true成功或同频率重复调用；false参数错误或后端失败
 * @note: 相同频率重复调用不清零；成功后禁止换频
 */
bool SysTime_Init(uint32_t core_clock_hz);
/**
 * @brief: 读取系统毫秒计数
 * @return {uint32_t} 32位毫秒计数，约49.7天回绕
 * @note: ISR单写；Cortex-M3对齐32位读取
 */
uint32_t SysTime_GetMs(void);
/**
 * @brief: 读取DWT周期计数
 * @return {uint32_t} 32位CPU周期计数
 * @note: 计数会回绕，耗时包含中断占用
 */
uint32_t SysTime_GetCycles(void);
/**
 * @brief: 读取每微秒CPU周期数
 * @return {uint32_t} 周期/us；未初始化为0
 */
uint32_t SysTime_GetCyclesPerUs(void);
/**
 * @brief: 累计1ms节拍
 * @return {NULL}
 * @note: 仅SysTick中断调用
 */
void SysTime_TickISR(void);

/* now 与 start 的真实间隔必须小于 2^32 ms；timeout <= 0x7FFFFFFF。 */
/**
 * @brief: 判断是否超时，支持计数回绕
 * @param {uint32_t} now_ms 当前时间(ms)，允许跨一次回绕
 * @param {uint32_t} start_ms 起始时间(ms)
 * @param {uint32_t} timeout_ms 超时阈值(ms)，0至0x7FFFFFFF
 * @return {bool} true已超时；false未到期或阈值无效
 * @note: 实际间隔须小于2^32 ms
 */
bool SysTime_HasElapsed(uint32_t now_ms, uint32_t start_ms, uint32_t timeout_ms);
#endif /* SYS_TIME_H */
