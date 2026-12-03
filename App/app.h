/**************************************************************************
 * @Function name  : app.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用初始化接口
 **************************************************************************/
#ifndef APP_H
#define APP_H
#include "fw_types.h"
/**
 * @brief: 应用初始化
 * @return {bool} true成功；false初始化失败
 * @note: 仅启动时调用；时基或BSP失败不注册任务
 */
bool App_Init(void);
#endif /* APP_H */
