/**************************************************************************
 * @Function name  : sys_monitor.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 系统诊断与任务统计
 **************************************************************************/
#include "sys_monitor.h"
#include "sys_time.h"

/* 启动阶段累计的错误位图，运行期只读 */
static uint32_t init_errors;

/**
 * @brief: 累计初始化错误位
 * @param {uint32_t} error_mask 初始化错误位掩码
 * @return {NULL}
 */
void SysMonitor_RecordInitError(uint32_t error_mask)
{
    init_errors |= error_mask;
}

/**
 * @brief: 读取系统诊断快照
 * @param {SysMonitor_Snapshot *} snapshot 快照输出，NULL时忽略
 * @return {NULL}
 * @note: 主循环采集，整体非原子快照
 */
void SysMonitor_GetSnapshot(SysMonitor_Snapshot *snapshot)
{
    /* 诊断为可选请求 */
    if (snapshot != NULL)
    {
        snapshot->uptime_ms = SysTime_GetMs();
        snapshot->state = SysState_Get();
        snapshot->active_faults = SysState_GetActiveFaults();
        snapshot->init_errors = init_errors;
        snapshot->task_count = Scheduler_Count();
    }
}

/**
 * @brief: 读取任务统计与平均耗时
 * @param {uint16_t} id 逻辑编号
 * @param {Scheduler_Stats *} stats 统计输出指针
 * @param {uint64_t *} average_us 平均耗时输出(us)，未运行时为0
 * @return {bool} true成功；false任务或输出指针无效
 */
bool SysMonitor_GetTaskStats(uint16_t id, Scheduler_Stats *stats, uint64_t *average_us)
{
    /* 先确认平均值输出和任务统计都有效，成功后才访问run_count */
    if ((average_us == NULL) || !Scheduler_GetStats(id, stats))
    {
        return false;
    }
    /* 未运行返回0，避免除零 */
    *average_us = (stats->run_count == 0U) ? 0U :
                  stats->total_time_us / stats->run_count;
    return true;
}
