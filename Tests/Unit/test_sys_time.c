/**************************************************************************
 * @Function name  : test_sys_time.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 时基初始化、换算与回绕测试
 **************************************************************************/
#include "sys_time.h"
#include "test_check.h"
extern unsigned fake_port_calls;
extern bool fake_port_success;
#ifndef TEST_CLOCK_HZ
/* 当前PC时间用例的模拟内核频率(Hz)，可由CMake覆盖以验证各F1主频 */
#define TEST_CLOCK_HZ 72000000U
#endif
/**
 * @brief: 执行时基初始化、换算与回绕测试的断言用例
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(void)
{
    CHECK(!SysTime_Init(0U));
    CHECK(!SysTime_Init(1234567U));
    CHECK(fake_port_calls == 0U);
    CHECK(!SysTime_Init(TEST_CLOCK_HZ));
    CHECK(fake_port_calls == 1U);
    fake_port_success = true;
    CHECK(SysTime_Init(TEST_CLOCK_HZ));
    CHECK(SysTime_Init(TEST_CLOCK_HZ));
    CHECK(!SysTime_Init(TEST_CLOCK_HZ / 2U));
    CHECK(fake_port_calls == 2U);
    CHECK(SysTime_GetMs() == 0U);
    SysTime_TickISR();
    CHECK(SysTime_GetMs() == 1U);
    CHECK(SysTime_GetCycles() == 123U);
    CHECK(SysTime_GetCyclesPerUs() == TEST_CLOCK_HZ / 1000000U);
    CHECK(SysTime_HasElapsed(5U, UINT32_MAX - 4U, 10U));
    CHECK(!SysTime_HasElapsed(4U, UINT32_MAX - 4U, 10U));
    CHECK(SysTime_HasElapsed(3U, 3U, 0U));
    CHECK(!SysTime_HasElapsed(3U, 3U, 0x80000000U));
    PASS();
}
