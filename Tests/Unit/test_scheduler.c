/**************************************************************************
 * @Function name  : test_scheduler.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 调度顺序、周期和统计测试
 **************************************************************************/
#include "scheduler.h"
#include "fake_time.h"
#include "system_config.h"
#include "test_check.h"
/* 保存回调执行标识，用于断言排序和每轮执行次数 */
static unsigned sequence[64];
/* 已记录的执行标识数量 */
static unsigned sequence_count;
/* 下一次测试回调模拟耗时(us)，推动后续任务出现可控迟到 */
static uint32_t callback_us;
/* 保存回调内部修改调度器的返回码，测试期望得到BUSY */
static Scheduler_Result inside_result;
/**
 * @brief: 记录任务顺序并模拟耗时
 * @param {void *} context 任务标识指针，非NULL
 * @return {NULL}
 * @note: 耗时由callback_us控制
 */
static void Callback(void *context)
{
    if (sequence_count < 64U) { sequence[sequence_count++] = *(unsigned *)context; }
    FakeTime_AdvanceUs(callback_us);
}
/**
 * @brief: 验证回调内调度修改保护
 * @param {void *} context 附加数据，未使用时为NULL
 * @return {NULL}
 * @note: 仅测试使用
 */
static void MutatingCallback(void *context)
{
    (void)context;
    inside_result = Scheduler_SetEnabled(1U, false);
    Scheduler_Run();
    Scheduler_Init();
}
/**
 * @brief: 执行调度顺序、周期和统计测试的断言用例
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(void)
{
    unsigned first = 1U, second = 2U;
    Scheduler_Task a = {1U, 20U, 10U, Callback, &first, true};
    Scheduler_Task b = {2U, 10U, 10U, Callback, &second, true};
    Scheduler_Stats stats;
    Scheduler_Task out;
    unsigned i;
    FakeTime_Set(0U, 0U); Scheduler_Init();
    CHECK(Scheduler_Register(NULL) == SCHEDULER_INVALID);
    a.period_ms = 0U; CHECK(Scheduler_Register(&a) == SCHEDULER_INVALID);
    a.period_ms = 0x80000000U; CHECK(Scheduler_Register(&a) == SCHEDULER_INVALID);
    a.period_ms = 10U; a.callback = NULL; CHECK(Scheduler_Register(&a) == SCHEDULER_INVALID);
    a.callback = Callback;
    CHECK(Scheduler_Register(&a) == SCHEDULER_OK);
    CHECK(Scheduler_Register(&a) == SCHEDULER_DUPLICATE);
    CHECK(Scheduler_Register(&b) == SCHEDULER_OK);
    CHECK(Scheduler_Count() == 2U);
    CHECK(Scheduler_GetTask(0U, &out) && out.id == 2U);
    CHECK(!Scheduler_GetTask(2U, &out));
    CHECK(!Scheduler_GetStats(9U, &stats));
    CHECK(!Scheduler_GetStats(1U, NULL));
    FakeTime_Set(9U, 0U); Scheduler_Run(); CHECK(sequence_count == 0U);
    callback_us = 100U;
    FakeTime_Set(10U, UINT32_MAX - 20U); Scheduler_Run();
    CHECK(sequence_count == 2U && sequence[0] == 2U && sequence[1] == 1U);
    CHECK(Scheduler_GetStats(1U, &stats));
    CHECK(stats.run_count == 1U && stats.max_time_us == 100U);
    CHECK(Scheduler_Register(&a) == SCHEDULER_BUSY);
    callback_us = 0U;
    FakeTime_Set(45U, 0U); Scheduler_Run();
    CHECK(Scheduler_GetStats(1U, &stats));
    CHECK(stats.run_count == 2U && stats.missed_periods == 2U && stats.max_delay_ms == 25U);
    Scheduler_Run(); CHECK(sequence_count == 4U);
    CHECK(Scheduler_SetEnabled(9U, false) == SCHEDULER_NOT_FOUND);
    CHECK(Scheduler_SetEnabled(1U, false) == SCHEDULER_OK);
    FakeTime_Set(1000U, 0U);
    CHECK(Scheduler_SetEnabled(1U, true) == SCHEDULER_OK);
    Scheduler_Run();
    CHECK(Scheduler_GetStats(1U, &stats) && stats.run_count == 2U);
    FakeTime_Set(1010U, 0U); Scheduler_Run();
    CHECK(Scheduler_GetStats(1U, &stats) && stats.run_count == 3U && stats.missed_periods == 2U);
    Scheduler_Init(); sequence_count = 0U;
    FakeTime_Set(UINT32_MAX - 4U, 0U);
    CHECK(Scheduler_Register(&a) == SCHEDULER_OK);
    FakeTime_Set(4U, 0U); Scheduler_Run(); CHECK(sequence_count == 0U);
    FakeTime_Set(5U, 0U); Scheduler_Run(); CHECK(sequence_count == 1U);
    Scheduler_Init(); FakeTime_Set(0U, 0U);
    a.callback = MutatingCallback;
    CHECK(Scheduler_Register(&a) == SCHEDULER_OK);
    FakeTime_Set(10U, 0U); Scheduler_Run();
    CHECK(inside_result == SCHEDULER_BUSY && Scheduler_Count() == 1U);
    Scheduler_Init(); a.callback = Callback;
    for (i = 0U; i < SYSTEM_MAX_TASKS; ++i)
    {
        a.id = (uint16_t)i;
        CHECK(Scheduler_Register(&a) == SCHEDULER_OK);
    }
    a.id = 100U; CHECK(Scheduler_Register(&a) == SCHEDULER_FULL);
    /* 前一任务耗时 25ms，后续任务在同轮观察到延迟与漏周期。 */
    Scheduler_Init(); FakeTime_Set(0U, 0U);
    a.id = 1U; a.order = 0U;
    CHECK(Scheduler_Register(&a) == SCHEDULER_OK);
    CHECK(Scheduler_Register(&b) == SCHEDULER_OK);
    callback_us = 25000U;
    FakeTime_Set(10U, 0U); Scheduler_Run();
    CHECK(Scheduler_GetStats(2U, &stats));
    CHECK(stats.max_delay_ms == 25U && stats.missed_periods == 2U && stats.max_time_us == 25000U);
    PASS();
}
