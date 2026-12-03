/**************************************************************************
 * @Function name  : sys_monitor.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 诊断快照与统计接口
 **************************************************************************/
#ifndef SYS_MONITOR_H
#define SYS_MONITOR_H
#include "sys_state.h"
#include "scheduler.h"

/* 系统诊断快照 */
typedef struct
{
    uint32_t uptime_ms;      /* 运行时间(ms)，允许回绕 */
    SysState state;          /* 当前状态 */
    uint32_t active_faults;  /* 活动故障位 */
    uint32_t init_errors;    /* 初始化错误位 */
    size_t task_count;       /* 已注册任务数 */
} SysMonitor_Snapshot;

/**
 * @brief: 累计初始化错误位
 * @param {uint32_t} error_mask 初始化错误位掩码
 * @return {NULL}
 */
void SysMonitor_RecordInitError(uint32_t error_mask);
/**
 * @brief: 读取系统诊断快照
 * @param {SysMonitor_Snapshot *} snapshot 快照输出，NULL时忽略
 * @return {NULL}
 * @note: 主循环采集，整体非原子快照
 */
void SysMonitor_GetSnapshot(SysMonitor_Snapshot *snapshot);
/**
 * @brief: 读取任务统计与平均耗时
 * @param {uint16_t} id 逻辑编号
 * @param {Scheduler_Stats *} stats 统计输出指针
 * @param {uint64_t *} average_us 平均耗时输出(us)，未运行时为0
 * @return {bool} true成功；false任务或输出指针无效
 */
bool SysMonitor_GetTaskStats(uint16_t id, Scheduler_Stats *stats, uint64_t *average_us);
#endif /* SYS_MONITOR_H */
