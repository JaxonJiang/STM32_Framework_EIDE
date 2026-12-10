/**************************************************************************
 * @Function name  : app.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用初始化分组与启动顺序
 **************************************************************************/
#include "app.h"
#include "app_tasks.h"
#include "bsp.h"
#include "scheduler.h"
#include "sys_time.h"
#include "system_clock.h"
#include "indicator_service.h"

/**
 * @brief: 应用上下文初始化
 * @return {NULL}
 */
static void App_Context_Init(void)
{
    Scheduler_Init(); /* 调度器 */
}

/**
 * @brief: 系统基础初始化
 * @return {bool} true成功；false时钟或时基失败
 */
static bool App_System_Init(void)
{
    bool clock_ok = SystemClock_Init(); /* 系统时钟 */
    bool time_ok;

    /* 时钟成功后再配置时基 */
    if (!clock_ok)
    {
        return false;
    }
    time_ok = SysTime_Init(SystemClock_GetHz()); /* 毫秒时基 */

    return clock_ok && time_ok;
}

/**
 * @brief: 板级硬件初始化
 * @return {bool} true成功；false初始化失败
 */
static bool App_Bsp_Init(void)
{
    bool bsp_ok = Bsp_Init(); /* 板级支持包 */

    return bsp_ok;
}

/**
 * @brief: 功能服务初始化
 * @return {NULL}
 */
static void App_Services_Init(void)
{
    IndicatorService_Init(SysTime_GetMs()); /* 指示灯 */
}

/**
 * @brief: 周期任务初始化
 * @return {bool} true成功；false注册失败
 */
static bool App_Tasks_Init(void)
{
    bool tasks_ok = AppTasks_Register(); /* 集中任务表 */

    return tasks_ok;
}

/**
 * @brief: 应用初始化
 * @return {bool} true成功；false初始化失败
 */
bool App_Init(void)
{
    bool system_ok;
    bool bsp_ok;
    bool tasks_ok;

    App_Context_Init();                  /* 软件上下文 */
    system_ok = App_System_Init();       /* 时钟与时基 */
    if (!system_ok)
    {
        return false;
    }

    bsp_ok = App_Bsp_Init();             /* 板级硬件 */
    if (!bsp_ok)
    {
        return false;
    }

    App_Services_Init();                 /* 功能服务 */
    tasks_ok = App_Tasks_Init();          /* 周期任务 */

    return system_ok && bsp_ok && tasks_ok;
}
