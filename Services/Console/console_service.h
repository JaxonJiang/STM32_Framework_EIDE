/**************************************************************************
 * @Function name  : console_service.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 串口命令与诊断接口
 **************************************************************************/
#ifndef CONSOLE_SERVICE_H
#define CONSOLE_SERVICE_H
#include "fw_types.h"

/* 命令回调：true接受，false拒绝，须非阻塞 */
typedef bool (*ConsoleService_CommandSink)(char command);
/**
 * @brief: 串口服务初始化
 * @param {ConsoleService_CommandSink} sink 命令回调，NULL时不转发
 * @return {NULL}
 */
void ConsoleService_Init(ConsoleService_CommandSink sink);
/**
 * @brief: 有界处理命令与诊断输出
 * @return {NULL}
 * @note: 部分写入保留偏移，后续继续
 */
void ConsoleService_Update(void);
/**
 * @brief: 请求一轮诊断报告
 * @return {NULL}
 * @note: 忙时丢弃新请求并计数
 */
void ConsoleService_RequestReport(void);
/**
 * @brief: 读取报告丢弃次数
 * @return {uint32_t} 报告丢弃次数
 */
uint32_t ConsoleService_GetDroppedReports(void);
#endif /* CONSOLE_SERVICE_H */
