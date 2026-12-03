/**************************************************************************
 * @Function name  : app_tasks.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 周期任务定义与集中注册
 **************************************************************************/
#include "app_tasks.h"
#include "scheduler.h"
#include "sys_time.h"
#include "sys_state.h"
#include "bsp_key.h"
#include "indicator_service.h"
#include "console_service.h"
#include "app_control.h"
#include "app_demo.h"
#include "app_config.h"

/**
 * @brief: 扫描按键并投递切换命令
 * @param {void *} context 附加数据，未使用时为NULL
 * @return {NULL}
 */
static void UpdateKeys(void *context)
{
    (void)context;
    BspKey_Update(SysTime_GetMs());
    /* 消费的是消抖后的一次按下事件，不是每次扫描的按住电平，长按不会连续切换状态 */
    if (BspKey_TakePressed(BSP_KEY_0))
    {
        (void)AppControl_PostCommand(APP_COMMAND_TOGGLE);
    }
}

/**
 * @brief: 处理串口输入输出
 * @param {void *} context 附加数据，未使用时为NULL
 * @return {NULL}
 */
static void UpdateUart(void *context)
{
    (void)context;
    ConsoleService_Update();
}

/**
 * @brief: 更新LED闪烁状态
 * @param {void *} context 附加数据，未使用时为NULL
 * @return {NULL}
 */
static void UpdateLed(void *context)
{
    (void)context;
    IndicatorService_Update(SysTime_GetMs(), SysState_Get() == SYS_STATE_FAULT);
}

/**
 * @brief: 处理应用命令和负载演示
 * @param {void *} context 附加数据，未使用时为NULL
 * @return {NULL}
 */
static void UpdateApplication(void *context)
{
    (void)context;
    AppControl_Update();
    AppDemo_Update();
}

/**
 * @brief: 请求诊断报告
 * @param {void *} context 附加数据，未使用时为NULL
 * @return {NULL}
 */
static void UpdateMonitor(void *context)
{
    (void)context;
    ConsoleService_RequestReport();
}

/* 集中注册周期任务 */
/* 字段：ID、顺序、周期ms、回调、上下文、启用 */
/* 字段顺序为：唯一编号、执行顺序、周期ms、回调、上下文、初始启用 */
static const Scheduler_Task task_table[] = {
    {1U, 10U, APP_KEY_PERIOD_MS, UpdateKeys, NULL, true},
    {2U, 20U, APP_UART_PERIOD_MS, UpdateUart, NULL, true},
    {3U, 30U, APP_LED_PERIOD_MS, UpdateLed, NULL, true},
    {4U, 40U, APP_CONTROL_PERIOD_MS, UpdateApplication, NULL, true},
    {5U, 50U, APP_MONITOR_PERIOD_MS, UpdateMonitor, NULL, true}
};

/**
 * @brief: 注册集中任务表
 * @return {bool} true全部成功；false部分注册失败
 * @note: 首次调度前调用；失败后锁定初始化故障
 */
bool AppTasks_Register(void)
{
    size_t i;
    for (i = 0U; i < sizeof(task_table) / sizeof(task_table[0]); ++i)
    {
        /* 首次失败就报告初始化错误 */
        if (Scheduler_Register(&task_table[i]) != SCHEDULER_OK)
        {
            return false;
        }
    }
    return true;
}
