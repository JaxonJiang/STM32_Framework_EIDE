/**************************************************************************
 * @Function name  : fake_time.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : PC模拟时间接口
 **************************************************************************/
#ifndef FAKE_TIME_H
#define FAKE_TIME_H
#include "fw_types.h"
/**
 * @brief: 设置模拟时间与周期
 * @param {uint32_t} ms 模拟时间(ms)
 * @param {uint32_t} cycles 模拟CPU周期
 * @return {NULL}
 * @note: 仅PC测试，可设置回绕边界
 */
void FakeTime_Set(uint32_t ms, uint32_t cycles);
/**
 * @brief: 推进模拟耗时
 * @param {uint32_t} us 推进时间(us)
 * @return {NULL}
 * @note: 按72MHz模拟，不等待真实时间
 */
void FakeTime_AdvanceUs(uint32_t us);
extern bool fake_time_init_success;
#endif
