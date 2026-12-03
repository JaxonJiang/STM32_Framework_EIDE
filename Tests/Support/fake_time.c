/**************************************************************************
 * @Function name  : fake_time.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : PC模拟时间
 **************************************************************************/
#include "fake_time.h"
#include "sys_time.h"
/* 可由测试任意设置的毫秒计数，用于覆盖正常时间和UINT32_MAX边界 */
static uint32_t now_ms;
/* 按72MHz模拟的32位DWT计数，允许自然回绕 */
static uint32_t now_cycles;
/* 累计不足1ms的微秒余量，防止多次短回调的模拟时间被截断丢失 */
static uint32_t fractional_us;
/* 由集成测试控制时间初始化的成功失败，替身不配置SysTick */
bool fake_time_init_success = true;
/**
 * @brief: 设置模拟时间与周期
 * @param {uint32_t} ms 模拟时间(ms)
 * @param {uint32_t} cycles 模拟CPU周期
 * @return {NULL}
 * @note: 仅PC测试，可设置回绕边界
 */
void FakeTime_Set(uint32_t ms, uint32_t cycles)
{
    now_ms = ms; now_cycles = cycles; fractional_us = 0U;
}
/**
 * @brief: 推进模拟耗时
 * @param {uint32_t} us 推进时间(us)
 * @return {NULL}
 * @note: 按72MHz模拟，不等待真实时间
 */
void FakeTime_AdvanceUs(uint32_t us)
{
    now_cycles += us * 72U;
    now_ms += us / 1000U;
    fractional_us += us % 1000U;
    now_ms += fractional_us / 1000U;
    fractional_us %= 1000U;
}
/**
 * @brief: PC替身：模拟时间初始化结果和允许的时钟参数
 * @param {uint32_t} hz 模拟频率(Hz)
 * @return {bool} 测试开关允许且hz为72MHz或8MHz时true，否则false
 * @note: 仅PC测试，不访问硬件
 */
bool SysTime_Init(uint32_t hz)
{
    return fake_time_init_success && ((hz == 72000000U) || (hz == 8000000U));
}
/**
 * @brief: PC替身：读取PC替身的毫秒计数
 * @return {uint32_t} now_ms变量的当前值
 * @note: 仅PC测试，不访问硬件
 */
uint32_t SysTime_GetMs(void) { return now_ms; }
/**
 * @brief: PC替身：读取PC替身的周期计数
 * @return {uint32_t} now_cycles变量的当前值
 * @note: 仅PC测试，不访问硬件
 */
uint32_t SysTime_GetCycles(void) { return now_cycles; }
/**
 * @brief: PC替身：提供测试使用的72MHz周期换算
 * @return {uint32_t} 固定72，即每微秒72周期
 * @note: 仅PC测试，不访问硬件
 */
uint32_t SysTime_GetCyclesPerUs(void) { return 72U; }
/**
 * @brief: PC替身：模拟一次1ms节拍事件
 * @return {NULL}
 * @note: 仅PC测试，不访问硬件
 */
void SysTime_TickISR(void) { ++now_ms; }
/**
 * @brief: PC替身：模拟生产时间模块的无符号差值超时判断
 * @param {uint32_t} now 当前时间(ms)
 * @param {uint32_t} start 起始时间(ms)
 * @param {uint32_t} timeout 超时阈值(ms)
 * @return {bool} 阈值不超过0x7FFFFFFF且已达到时true，否则false
 * @note: 仅PC测试，不访问硬件
 */
bool SysTime_HasElapsed(uint32_t now, uint32_t start, uint32_t timeout)
{
    return (timeout <= 0x7FFFFFFFU) && ((uint32_t)(now - start) >= timeout);
}
