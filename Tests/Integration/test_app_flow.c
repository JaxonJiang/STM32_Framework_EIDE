/**************************************************************************
 * @Function name  : test_app_flow.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用命令与初始化失败测试
 **************************************************************************/
#include "app.h"
#include "app_control.h"
#include "scheduler.h"
#include "sys_state.h"
#include "sys_monitor.h"
#include "sys_types.h"
#include "fake_time.h"
#include "fake_board.h"
#include "console_service.h"
#include "indicator_service.h"
#include "app_config.h"
#include "test_check.h"
#include <string.h>

/**
 * @brief: 推进到指定时刻并调度一次
 * @param {uint32_t} ms 模拟时间(ms)
 * @return {NULL}
 */
static void RunTo(uint32_t ms)
{
    FakeTime_Set(ms, ms * 72000U);
    Scheduler_Run();
}

/**
 * @brief: 执行应用命令与初始化失败测试的断言用例
 * @param {int} argc 参数数量
 * @param {char **} argv 测试参数
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(int argc, char **argv)
{
    SysMonitor_Snapshot snapshot;
    Scheduler_Stats stats;
    uint64_t average;
    unsigned i;
    if (argc > 1)
    {
        uint32_t expected_errors = SYS_INIT_OK;
        bool all_failed = strcmp(argv[1], "all") == 0;
        if (all_failed || (strcmp(argv[1], "clock") == 0))
        {
            fake_clock_success = false;
            expected_errors |= SYS_INIT_CLOCK;
        }
        if (all_failed || (strcmp(argv[1], "time") == 0))
        {
            fake_time_init_success = false;
            expected_errors |= SYS_INIT_TIME;
        }
        if (all_failed || (strcmp(argv[1], "bsp") == 0))
        {
            fake_bsp_success = false;
            expected_errors |= SYS_INIT_BSP;
        }
        CHECK(!App_Init());
        CHECK(SysState_Get() == SYS_STATE_FAULT);
        CHECK(!SysState_IsRunPermitted());
        CHECK(!SysState_AcknowledgeFault());
        CHECK(AppControl_PostCommand(APP_COMMAND_CLEAR));
        AppControl_Update();
        CHECK(SysState_Get() == SYS_STATE_FAULT);
        SysMonitor_GetSnapshot(&snapshot);
        CHECK(snapshot.init_errors == expected_errors);
        if (strcmp(argv[1], "clock") == 0)
        {
            CHECK(snapshot.init_errors == SYS_INIT_CLOCK);
            CHECK(Scheduler_Count() == 5U);
        }
        else
        {
            CHECK(Scheduler_Count() == 0U);
        }
        PASS();
    }
    CHECK(App_Init());
    CHECK(SysState_Get() == SYS_STATE_IDLE);
    CHECK(Scheduler_Count() == 5U);
    FakeBoard_Receive("s"); RunTo(10U);
    CHECK(SysState_Get() == SYS_STATE_IDLE);
    RunTo(100U); CHECK(SysState_IsRunPermitted());
    FakeBoard_Receive("x"); RunTo(110U); RunTo(200U);
    CHECK(SysState_Get() == SYS_STATE_STOP);
    FakeBoard_Receive("s"); RunTo(210U); RunTo(300U);
    CHECK(SysState_Get() == SYS_STATE_STOP);
    FakeBoard_Receive("r"); RunTo(310U); RunTo(400U);
    CHECK(SysState_Get() == SYS_STATE_IDLE);
    FakeBoard_PressKey(); RunTo(500U); CHECK(SysState_IsRunPermitted());
    FakeBoard_Receive("f"); RunTo(510U); RunTo(600U);
    CHECK(SysState_Get() == SYS_STATE_FAULT && !SysState_IsRunPermitted());
    FakeBoard_Receive("s"); RunTo(610U); RunTo(700U);
    CHECK(SysState_Get() == SYS_STATE_FAULT);
    FakeBoard_Receive("c"); RunTo(710U); RunTo(800U);
    CHECK(SysState_Get() == SYS_STATE_IDLE && !SysState_IsRunPermitted());
    FakeBoard_Receive("sxf"); RunTo(810U); RunTo(900U);
    CHECK(SysState_Get() == SYS_STATE_FAULT);
    FakeBoard_Receive("c"); RunTo(910U); RunTo(1000U);
    CHECK(SysState_Get() == SYS_STATE_IDLE);
    CHECK(SysMonitor_GetTaskStats(1U, &stats, &average) && stats.run_count != 0U);
    CHECK(!SysMonitor_GetTaskStats(1U, &stats, NULL));
    fake_uart_blocked = true;
    ConsoleService_RequestReport();
    for (i = 0U; i < 5U; ++i) { ConsoleService_Update(); }
    ConsoleService_RequestReport();
    CHECK(ConsoleService_GetDroppedReports() > 0U);
    fake_uart_blocked = false;
    for (i = 0U; i < 200U; ++i) { ConsoleService_Update(); }
    CHECK(strstr(fake_uart_output, "FW 1.0.0") != NULL);
    CHECK(strstr(fake_uart_output, "task=5") != NULL);
    CHECK(fake_uart_largest_write <= APP_CONSOLE_OUTPUT_BUDGET);
    IndicatorService_Init(0U);
    fake_led_on = false;
    IndicatorService_Update(499U, false); CHECK(!fake_led_on);
    IndicatorService_Update(500U, false); CHECK(fake_led_on);
    IndicatorService_Update(501U, true); CHECK(fake_led_on);
    IndicatorService_Update(600U, true); CHECK(fake_led_on);
    IndicatorService_Update(601U, true); CHECK(!fake_led_on);
    PASS();
}
