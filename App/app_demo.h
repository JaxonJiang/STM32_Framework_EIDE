/**************************************************************************
 * @Function name  : app_demo.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 计算负载演示接口
 **************************************************************************/
#ifndef APP_DEMO_H
#define APP_DEMO_H
/**
 * @brief: 请求一次计算负载
 * @return {NULL}
 * @note: 仅APP_DEMO_ENABLE=1时有效
 */
void AppDemo_RequestLoad(void);
/**
 * @brief: 执行待处理的有界负载
 * @return {NULL}
 * @note: 仅演示使用，会延迟后续任务
 */
void AppDemo_Update(void);
#endif /* APP_DEMO_H */
