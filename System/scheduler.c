/**************************************************************************
 * @Function name  : scheduler.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 静态协作式任务调度与统计
 **************************************************************************/
#include "scheduler.h"
#include "sys_time.h"
#include "system_config.h"

/* 调度器私有任务槽 */
typedef struct
{
    Scheduler_Task task;       /* 任务配置副本 */
    Scheduler_Stats stats;     /* 独立运行统计 */
    uint32_t next_release_ms;  /* 下次计划时刻(ms)，允许回绕 */
} TaskSlot;

/* 主循环独占的静态任务槽 */
static TaskSlot tasks[SYSTEM_MAX_TASKS];
/* 已注册槽数量 */
static size_t task_count;
/* 调度重入保护：遍历和回调期间为true，避免内部指针失效 */
static bool running;
/* 首次调度后锁定注册阶段，运行期只允许按接口启停已有任务 */
static bool started;

/**
 * @brief: 按编号查找任务
 * @param {uint16_t} id 逻辑编号
 * @return {TaskSlot *} 内部任务槽；不存在返回NULL
 */
static TaskSlot *FindTask(uint16_t id)
{
    size_t i;
    for (i = 0U; i < task_count; ++i)
    {
        if (tasks[i].task.id == id)
        {
            return &tasks[i];
        }
    }
    return NULL;
}

/**
 * @brief: 初始化任务表
 * @return {NULL}
 * @note: 回调执行中忽略重置
 */
void Scheduler_Init(void)
{
    /* 执行回调时忽略重置，避免清空调度器正在遍历的任务表 */
    if (!running)
    {
        task_count = 0U;
        started = false;
    }
}

/**
 * @brief: 注册任务并按order排序
 * @param {const Scheduler_Task *} task 配置指针；回调非NULL，周期1～0x7FFFFFFF ms
 * @return {Scheduler_Result} OK成功；INVALID参数错；DUPLICATE重复；FULL已满；BUSY注册已关闭
 * @note: 首次到期为当前时间加周期；首次调度后禁止注册
 */
Scheduler_Result Scheduler_Register(const Scheduler_Task *task)
{
    TaskSlot slot = {0};
    size_t index;
    /* 调度开始后关闭注册，避免改变任务表 */
    if (running || started)
    {
        return SCHEDULER_BUSY;
    }
    /* 拒绝空参数和非法周期，保留半范围回绕判定 */
    if ((task == NULL) || (task->callback == NULL) || (task->period_ms == 0U) ||
        (task->period_ms > SYSTEM_MAX_INTERVAL_MS))
    {
        return SCHEDULER_INVALID;
    }
    /* 编号用于启停和统计查询，重复会让同一编号对应多个任务，必须拒绝 */
    if (FindTask(task->id) != NULL)
    {
        return SCHEDULER_DUPLICATE;
    }
    /* 静态数组不能扩容 */
    if (task_count >= SYSTEM_MAX_TASKS)
    {
        return SCHEDULER_FULL;
    }
    slot.task = *task;
    /* 首次执行等待完整周期，不在注册时立即执行回调 */
    slot.next_release_ms = SysTime_GetMs() + task->period_ms;
    index = task_count;
    /* 稳定排序：相同 order 按注册顺序执行。 */
    while ((index > 0U) && (tasks[index - 1U].task.order > task->order))
    {
        tasks[index] = tasks[index - 1U];
        --index;
    }
    tasks[index] = slot;
    ++task_count;
    return SCHEDULER_OK;
}

/**
 * @brief: 启用或禁用任务
 * @param {uint16_t} id 逻辑编号
 * @param {bool} enabled true启用，false禁用
 * @return {Scheduler_Result} OK成功；NOT_FOUND未找到；BUSY正在调度
 * @note: 回调中禁止调用；重新启用后等待完整周期
 */
Scheduler_Result Scheduler_SetEnabled(uint16_t id, bool enabled)
{
    TaskSlot *slot;
    /* 回调中禁止改变启停状态，避免本轮执行集合随调用链变化 */
    if (running)
    {
        return SCHEDULER_BUSY;
    }
    slot = FindTask(id);
    /* 没有匹配编号时不能解引用槽指针 */
    if (slot == NULL)
    {
        return SCHEDULER_NOT_FOUND;
    }
    /* 重新启用等待完整周期，重复启用不改相位 */
    if (enabled && !slot->task.enabled)
    {
        slot->next_release_ms = SysTime_GetMs() + slot->task.period_ms;
    }
    slot->task.enabled = enabled;
    return SCHEDULER_OK;
}

/**
 * @brief: 读取任务统计副本
 * @param {uint16_t} id 逻辑编号
 * @param {Scheduler_Stats *} stats 统计输出指针
 * @return {bool} true成功；false编号或指针无效
 */
bool Scheduler_GetStats(uint16_t id, Scheduler_Stats *stats)
{
    TaskSlot *slot = FindTask(id);
    /* 查询必须同时有有效任务和接收对象，失败时不改调用方输出 */
    if ((slot == NULL) || (stats == NULL))
    {
        return false;
    }
    *stats = slot->stats;
    return true;
}

/**
 * @brief: 按调度下标读取任务配置
 * @param {size_t} index 调度表下标，非任务ID
 * @param {Scheduler_Task *} task 任务配置
 * @return {bool} true成功；false下标或指针无效
 */
bool Scheduler_GetTask(size_t index, Scheduler_Task *task)
{
    /* 这里使用排序后的数组下标，而不是任务编号 */
    if ((index >= task_count) || (task == NULL))
    {
        return false;
    }
    *task = tasks[index].task;
    return true;
}

/**
 * @brief: 读取任务数量
 * @return {size_t} 已注册任务数量
 */
size_t Scheduler_Count(void)
{
    return task_count;
}

/**
 * @brief: 执行到期任务并更新统计
 * @return {NULL}
 * @note: 非抢占；跳过积压并保持相位。检查间隔须小于2^31 ms，测量须短于一次DWT回绕
 */
void Scheduler_Run(void)
{
    size_t i;
    /* 实际内核频率决定周期到us的换算 */
    uint32_t cycles_per_us = SysTime_GetCyclesPerUs();
    /* 拒绝重入及无效时基，避免除零 */
    if (running || (cycles_per_us == 0U))
    {
        return;
    }
    running = true;
    started = true;
    for (i = 0U; i < task_count; ++i)
    {
        TaskSlot *slot = &tasks[i];
        uint32_t now_ms = SysTime_GetMs();
        /* 无符号差支持回绕；未到期时结果大于半范围 */
        uint32_t late_ms = now_ms - slot->next_release_ms;
        /* 仅执行启用且已到期的任务 */
        if (slot->task.enabled && (late_ms <= SYSTEM_MAX_INTERVAL_MS))
        {
            /* 跳过积压周期，本轮只执行一次 */
            uint32_t skipped = late_ms / slot->task.period_ms;
            uint32_t start_cycles;
            uint32_t elapsed_us;
            slot->stats.missed_periods += skipped;
            if (late_ms > slot->stats.max_delay_ms)
            {
                slot->stats.max_delay_ms = late_ms;
            }
            /* 沿原计划推进整周期，避免相位漂移 */
            slot->next_release_ms += (skipped + 1U) * slot->task.period_ms;
            start_cycles = SysTime_GetCycles();
            /* 回调返回后才执行后续任务 */
            slot->task.callback(slot->task.context);
            /* 周期差支持一次回绕，包含中断耗时 */
            elapsed_us = (SysTime_GetCycles() - start_cycles) / cycles_per_us;
            ++slot->stats.run_count;
            slot->stats.total_time_us += elapsed_us;
            if (elapsed_us > slot->stats.max_time_us)
            {
                slot->stats.max_time_us = elapsed_us;
            }
        }
    }
    running = false;
}
