/**************************************************************************
 * @Function name  : app_tasks.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 集中任务注册接口
 **************************************************************************/
#ifndef APP_TASKS_H
#define APP_TASKS_H
#include "fw_types.h"
/**
 * @brief: 注册集中任务表
 * @return {bool} true全部成功；false部分注册失败
 * @note: 首次调度前调用；失败后锁定初始化故障
 */
bool AppTasks_Register(void);
#endif /* APP_TASKS_H */
