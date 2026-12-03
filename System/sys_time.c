/**************************************************************************
 * @Function name  : sys_time.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 毫秒时基与超时判断
 **************************************************************************/
#include "sys_time.h"
#include "system_config.h"
#include "sys_time_port.h"

/* SysTick ISR单写，主循环读取 */
static volatile uint32_t system_tick_ms;
/* 仅主循环初始化阶段写入 */
static bool initialized;
/* 第一次成功初始化时保存的实际Hz */
static uint32_t configured_clock_hz;

/**
 * @brief: 系统时基初始化
 * @param {uint32_t} core_clock_hz 实际内核频率(Hz)，至少1MHz且为1MHz整数倍
 * @return {bool} true成功或同频率重复调用；false参数错误或后端失败
 * @note: 相同频率重复调用不清零；成功后禁止换频
 */
bool SysTime_Init(uint32_t core_clock_hz)
{
    /* 相同频率重复调用直接复用，不清零运行时间 */
    if (initialized)
    {
        return core_clock_hz == configured_clock_hz;
    }
    /* 整数us统计要求每微秒周期为正整数 */
    if ((core_clock_hz < 1000000U) || ((core_clock_hz % 1000000U) != 0U) ||
        !SysTimePort_Init(core_clock_hz))
    {
        return false;
    }
    configured_clock_hz = core_clock_hz;
    initialized = true;
    return true;
}

/**
 * @brief: 读取系统毫秒计数
 * @return {uint32_t} 32位毫秒计数，约49.7天回绕
 * @note: ISR单写；Cortex-M3对齐32位读取
 */
uint32_t SysTime_GetMs(void)
{
    return system_tick_ms;
}

/**
 * @brief: 读取DWT周期计数
 * @return {uint32_t} 32位CPU周期计数
 * @note: 计数会回绕，耗时包含中断占用
 */
uint32_t SysTime_GetCycles(void)
{
    return SysTimePort_GetCycles();
}

/**
 * @brief: 读取每微秒CPU周期数
 * @return {uint32_t} 周期/us；未初始化为0
 */
uint32_t SysTime_GetCyclesPerUs(void)
{
    return configured_clock_hz / 1000000U;
}

/**
 * @brief: 累计1ms节拍
 * @return {NULL}
 * @note: 仅SysTick中断调用
 */
void SysTime_TickISR(void)
{
    ++system_tick_ms;
}

/**
 * @brief: 判断是否超时，支持计数回绕
 * @param {uint32_t} now_ms 当前时间(ms)，允许跨一次回绕
 * @param {uint32_t} start_ms 起始时间(ms)
 * @param {uint32_t} timeout_ms 超时阈值(ms)，0至0x7FFFFFFF
 * @return {bool} true已超时；false未到期或阈值无效
 * @note: 实际间隔须小于2^32 ms
 */
bool SysTime_HasElapsed(uint32_t now_ms, uint32_t start_ms, uint32_t timeout_ms)
{
    /* 限制超时阈值并使用无符号差值，避免直接比较绝对截止时刻在UINT32_MAX附近失效 */
    return (timeout_ms <= SYSTEM_MAX_INTERVAL_MS) &&
           ((uint32_t)(now_ms - start_ms) >= timeout_ms);
}
