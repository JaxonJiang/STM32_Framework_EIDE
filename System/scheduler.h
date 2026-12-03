/**************************************************************************
 * @Function name  : scheduler.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 任务配置、统计与调度接口
 **************************************************************************/
#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "fw_types.h"

/* 任务回调：主循环执行，须及时返回 */
typedef void (*Scheduler_Callback)(void *context);
/* 配置指针；回调非NULL，周期1～0x7FFFFFFF ms，注册时复制 */
/* 配置指针；回调非NULL，周期1～0x7FFFFFFF ms，注册时复制 */
/* 配置指针；回调非NULL，周期1～0x7FFFFFFF ms，注册时复制 */
/* 任务配置，注册时复制 */
typedef struct
{
    uint16_t id;                  /* 唯一编号，非下标 */
    uint16_t order;               /* 执行顺序，小值优先，不抢占 */
    uint32_t period_ms;           /* 周期(ms)，1～0x7FFFFFFF */
    Scheduler_Callback callback;  /* 到期回调，非NULL */
    void *context;                /* 回调数据，生命周期覆盖任务 */
    bool enabled;                 /* 是否参与调度 */
} Scheduler_Task;

/* 任务累计统计，耗时单位us */
typedef struct
{
    uint64_t run_count;       /* 实际执行次数 */
    uint64_t missed_periods;  /* 跳过的周期数 */
    uint64_t total_time_us;   /* 累计耗时(us) */
    uint32_t max_time_us;     /* 最大耗时(us) */
    uint32_t max_delay_ms;    /* 最大迟到(ms) */
} Scheduler_Stats;

/* 调度接口结果 */
typedef enum
{
    SCHEDULER_OK = 0,     /* 成功 */
    SCHEDULER_INVALID,    /* 参数无效 */
    SCHEDULER_DUPLICATE,  /* 编号重复 */
    SCHEDULER_FULL,       /* 任务槽已满 */
    SCHEDULER_NOT_FOUND,  /* 编号不存在 */
    SCHEDULER_BUSY        /* 当前不允许此操作 */
} Scheduler_Result;

/* 所有 API 仅限主循环；回调内禁止注册/启停/重置，不允许递归调度。 */
/**
 * @brief: 初始化任务表
 * @return {NULL}
 * @note: 回调执行中忽略重置
 */
void Scheduler_Init(void);
/**
 * @brief: 注册任务并按order排序
 * @param {const Scheduler_Task *} task 配置指针；回调非NULL，周期1～0x7FFFFFFF ms
 * @return {Scheduler_Result} OK成功；INVALID参数错；DUPLICATE重复；FULL已满；BUSY注册已关闭
 * @note: 首次到期为当前时间加周期；首次调度后禁止注册
 */
Scheduler_Result Scheduler_Register(const Scheduler_Task *task);
/**
 * @brief: 启用或禁用任务
 * @param {uint16_t} id 逻辑编号
 * @param {bool} enabled true启用，false禁用
 * @return {Scheduler_Result} OK成功；NOT_FOUND未找到；BUSY正在调度
 * @note: 回调中禁止调用；重新启用后等待完整周期
 */
Scheduler_Result Scheduler_SetEnabled(uint16_t id, bool enabled);
/**
 * @brief: 读取任务统计副本
 * @param {uint16_t} id 逻辑编号
 * @param {Scheduler_Stats *} stats 统计输出指针
 * @return {bool} true成功；false编号或指针无效
 */
bool Scheduler_GetStats(uint16_t id, Scheduler_Stats *stats);
/**
 * @brief: 按调度下标读取任务配置
 * @param {size_t} index 调度表下标，非任务ID
 * @param {Scheduler_Task *} task 任务配置
 * @return {bool} true成功；false下标或指针无效
 */
bool Scheduler_GetTask(size_t index, Scheduler_Task *task);
/**
 * @brief: 读取任务数量
 * @return {size_t} 已注册任务数量
 */
size_t Scheduler_Count(void);
/**
 * @brief: 执行到期任务并更新统计
 * @return {NULL}
 * @note: 非抢占；跳过积压并保持相位。检查间隔须小于2^31 ms，测量须短于一次DWT回绕
 */
void Scheduler_Run(void);
#endif /* SCHEDULER_H */
