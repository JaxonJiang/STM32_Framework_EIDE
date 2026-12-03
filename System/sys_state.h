/**************************************************************************
 * @Function name  : sys_state.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 系统状态与故障接口
 **************************************************************************/
#ifndef SYS_STATE_H
#define SYS_STATE_H
#include "fw_types.h"

/* 基础系统状态，由主循环管理 */
typedef enum
{
    SYS_STATE_INIT = 0, /* 初始化 */
    SYS_STATE_IDLE,     /* 待机 */
    SYS_STATE_RUNNING,  /* 运行许可 */
    SYS_STATE_STOP,     /* 停止，须复位再启动 */
    SYS_STATE_FAULT     /* 故障锁定 */
} SysState;

/**
 * @brief: 初始化系统状态
 * @return {NULL}
 * @note: 仅初始化使用，不用于运行期清故障
 */
void SysState_Init(void);
/**
 * @brief: 结束初始化，进入待机或故障
 * @param {bool} success 初始化结果
 * @return {bool} true进入IDLE；false转换失败或进入FAULT
 */
bool SysState_CompleteInit(bool success);
/**
 * @brief: 检查许可并进入运行态
 * @param {bool} conditions_met 上层运行许可
 * @return {bool} true进入RUNNING；false许可不足
 * @note: 仅管理软件状态，不直接控制执行器
 */
bool SysState_Start(bool conditions_met);
/**
 * @brief: 从运行态进入停止态
 * @return {bool} true进入STOP；false原状态不符
 */
bool SysState_Stop(void);
/**
 * @brief: 从停止态回到待机
 * @return {bool} true进入IDLE；false原状态不符
 */
bool SysState_ResetStop(void);
/**
 * @brief: 锁存故障并进入FAULT
 * @param {uint32_t} fault_mask 故障位掩码
 * @return {bool} true已锁存；false掩码为0
 */
bool SysState_RaiseFault(uint32_t fault_mask);
/**
 * @brief: 清除指定故障位
 * @param {uint32_t} fault_mask 故障位掩码
 * @return {bool} true已清位；false不在FAULT
 * @note: 清位后仍保持FAULT
 */
bool SysState_ClearFault(uint32_t fault_mask);
/**
 * @brief: 确认故障解除并回到待机
 * @return {bool} true进入IDLE；false仍有故障或初始化未成功
 * @note: 初始化失败不能通过此接口解除；确认后仍需重新启动
 */
bool SysState_AcknowledgeFault(void);
/**
 * @brief: 读取系统状态
 * @return {SysState} 当前状态
 */
SysState SysState_Get(void);
/**
 * @brief: 读取活动故障位
 * @return {uint32_t} 故障位掩码，0表示无活动故障
 */
uint32_t SysState_GetActiveFaults(void);
/**
 * @brief: 读取软件运行许可
 * @return {bool} true允许运行；false禁止
 * @note: 软件许可不代替硬件安全措施
 */
bool SysState_IsRunPermitted(void);
#endif /* SYS_STATE_H */
