/**************************************************************************
 * @Function name  : app_control.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用命令与故障定义
 **************************************************************************/
#ifndef APP_CONTROL_H
#define APP_CONTROL_H
#include "fw_types.h"

/* 应用请求，入队后由应用任务处理 */
typedef enum
{
    APP_COMMAND_NONE = 0,  /* 占位，不可入队 */
    APP_COMMAND_TOGGLE,    /* 推进一次启停状态 */
    APP_COMMAND_START,     /* 待机启动 */
    APP_COMMAND_STOP,      /* 运行停止 */
    APP_COMMAND_RESET,     /* 停止复位 */
    APP_COMMAND_FAULT,     /* 注入演示故障 */
    APP_COMMAND_CLEAR,     /* 清演示故障并确认 */
    APP_COMMAND_LOAD       /* 请求一次演示负载 */
} AppCommand;

/* 应用故障原因位：初始化未完整成功，不能由演示清故障命令解除 */
#define APP_FAULT_INIT       0x00000001UL
/* 应用故障原因位：串口可注入/清除的演示故障，与初始化故障独立 */
#define APP_FAULT_DEMO       0x00000002UL

/**
 * @brief: 将应用命令入队
 * @param {AppCommand} command 输入字符或应用命令
 * @return {bool} true已入队；false命令无效或队列满
 * @note: 入队成功不代表状态转换成功
 */
bool AppControl_PostCommand(AppCommand command);
/**
 * @brief: 应用控制初始化
 * @return {NULL}
 */
void AppControl_Init(void);
/**
 * @brief: 有界消费命令队列
 * @return {NULL}
 * @note: 每轮最多处理队列容量次
 */
void AppControl_Update(void);
#endif /* APP_CONTROL_H */
