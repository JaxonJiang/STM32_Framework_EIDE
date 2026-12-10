/**************************************************************************
 * @Function name  : fake_time_port.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : PC时基后端替身
 **************************************************************************/
#include "sys_time_port.h"
/* 测试观测后端初始化次数，确认非法频率不调用后端、重复初始化不重复配置 */
unsigned fake_port_calls;
/* 模拟硬件后端返回值，初始false，用于验证失败后允许重试 */
bool fake_port_success;
/**
 * @brief: PC替身：累计后端初始化调用次数并返回测试开关
 * @param {uint32_t} hz 模拟频率(Hz)
 * @return {bool} fake_port_success的当前值；不校验hz
 * @note: 仅PC测试，不访问硬件
 */
bool SysTimePort_Init(uint32_t hz)
{
    (void)hz; ++fake_port_calls; return fake_port_success;
}
/**
 * @brief: PC替身：返回固定硬件周期读数以隔离真实DWT
 * @return {uint32_t} 固定123，用于确认时间模块正确转发后端读取
 * @note: 仅PC测试，不访问硬件
 */
uint32_t SysTimePort_GetCycles(void) { return 123U; }
