/**************************************************************************
 * @Function name  : app_tasks.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 单个LED任务与注册
 **************************************************************************/
#include "app_tasks.h"
#include "scheduler.h"
#include "sys_time.h"
#include "indicator_service.h"
#include "app_config.h"

/**
 * @brief: 检查LED翻转条件
 * @param {void *} context 未使用
 * @return {NULL}
 */
static void UpdateLed(void *context)
{
    (void)context;
    IndicatorService_Update(SysTime_GetMs());
}

/* 编号、顺序、周期ms、函数、附加参数、启用 */
static const Scheduler_Task task_table[] = {
    {3U, 30U, APP_LED_PERIOD_MS, UpdateLed, NULL, true}};

/**
 * @brief: 注册LED周期任务
 * @return {bool} true成功；false注册失败
 */
bool AppTasks_Register(void)
{
    return Scheduler_Register(&task_table[0]) == SCHEDULER_OK;
}
