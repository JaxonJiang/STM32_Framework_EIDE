/**************************************************************************
 * @Function name  : sys_state.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02 15:59:44
 * @Description    : 系统状态与故障锁定
 **************************************************************************/
#include "sys_state.h"

/* 主循环独占的基础系统状态 */
static SysState state = SYS_STATE_INIT;
/* 故障原因位图，多个原因可同时存在 */
static uint32_t active_faults;
/* 只在启动完整成功后置true，阻止初始化失败被运行期清故障命令绕过 */
static bool initialization_ok;

/**
 * @brief: 初始化系统状态
 * @return {NULL}
 * @note: 仅初始化使用，不用于运行期清故障
 */
void SysState_Init(void)
{
    state = SYS_STATE_INIT;
    active_faults = 0U;
    initialization_ok = false;
}

/**
 * @brief: 结束初始化，进入待机或故障
 * @param {bool} success 初始化结果
 * @return {bool} true进入IDLE；false转换失败或进入FAULT
 */
bool SysState_CompleteInit(bool success)
{
    /* 只允许从初始化阶段完成启动，防止运行中重新宣告初始化成功覆盖现有状态 */
    if (state != SYS_STATE_INIT)
    {
        return false;
    }
    state = (success && (active_faults == 0U)) ? SYS_STATE_IDLE : SYS_STATE_FAULT;
    initialization_ok = state == SYS_STATE_IDLE;
    return state == SYS_STATE_IDLE;
}

/**
 * @brief: 检查许可并进入运行态
 * @param {bool} conditions_met 上层运行许可
 * @return {bool} true进入RUNNING；false许可不足
 * @note: 仅管理软件状态，不直接控制执行器
 */
bool SysState_Start(bool conditions_met)
{
    /* 仅无故障且满足许可的待机态可启动 */
    if ((state != SYS_STATE_IDLE) || !conditions_met || (active_faults != 0U))
    {
        return false;
    }
    state = SYS_STATE_RUNNING;
    return true;
}

/**
 * @brief: 从运行态进入停止态
 * @return {bool} true进入STOP；false原状态不符
 */
bool SysState_Stop(void)
{
    /* 只有运行态接受停止请求，防止停止命令把FAULT或INIT改写成普通STOP */
    if (state != SYS_STATE_RUNNING)
    {
        return false;
    }
    state = SYS_STATE_STOP;
    return true;
}

/**
 * @brief: 从停止态回到待机
 * @return {bool} true进入IDLE；false原状态不符
 */
bool SysState_ResetStop(void)
{
    /* 停止复位只处理STOP，不能作为清除FAULT或跳过初始化的捷径 */
    if (state != SYS_STATE_STOP)
    {
        return false;
    }
    state = SYS_STATE_IDLE;
    return true;
}

/**
 * @brief: 锁存故障并进入FAULT
 * @param {uint32_t} fault_mask 故障位掩码
 * @return {bool} true已锁存；false掩码为0
 */
bool SysState_RaiseFault(uint32_t fault_mask)
{
    /* 没有故障原因时不制造一个无法说明来源的FAULT，调用方必须提供非零原因位 */
    if (fault_mask == 0U)
    {
        return false;
    }
    active_faults |= fault_mask;
    state = SYS_STATE_FAULT;
    return true;
}

/**
 * @brief: 清除指定故障位
 * @param {uint32_t} fault_mask 故障位掩码
 * @return {bool} true已清位；false不在FAULT
 * @note: 清位后仍保持FAULT
 */
bool SysState_ClearFault(uint32_t fault_mask)
{
    /* 故障位只在明确的故障处置流程中清除 */
    if (state != SYS_STATE_FAULT)
    {
        return false;
    }
    active_faults &= ~fault_mask;
    return true;
}

/**
 * @brief: 确认故障解除并回到待机
 * @return {bool} true进入IDLE；false仍有故障或初始化未成功
 * @note: 初始化失败不能通过此接口解除；确认后仍需重新启动
 */
bool SysState_AcknowledgeFault(void)
{
    /* 故障须清完且初始化曾成功，才能人工确认 */
    if ((state != SYS_STATE_FAULT) || (active_faults != 0U) || !initialization_ok)
    {
        return false;
    }
    state = SYS_STATE_IDLE;
    return true;
}

/**
 * @brief: 读取系统状态
 * @return {SysState} 当前状态
 */
SysState SysState_Get(void)
{
    return state;
}

/**
 * @brief: 读取活动故障位
 * @return {uint32_t} 故障位掩码，0表示无活动故障
 */
uint32_t SysState_GetActiveFaults(void)
{
    return active_faults;
}

/**
 * @brief: 读取软件运行许可
 * @return {bool} true允许运行；false禁止
 * @note: 软件许可不代替硬件安全措施
 */
bool SysState_IsRunPermitted(void)
{
    /* 许可同时看状态和故障位 */
    return (state == SYS_STATE_RUNNING) && (active_faults == 0U);
}
