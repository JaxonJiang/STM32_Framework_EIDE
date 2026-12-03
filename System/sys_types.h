/**************************************************************************
 * @Function name  : sys_types.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 初始化错误码
 **************************************************************************/
#ifndef SYS_TYPES_H
#define SYS_TYPES_H
#include "fw_types.h"

/* 初始化错误位，可按位或组合 */
typedef enum
{
    SYS_INIT_OK = 0U,          /* 无错误 */
    SYS_INIT_CLOCK = 1U << 0,  /* 时钟失败 */
    SYS_INIT_TIME = 1U << 1,   /* 时基失败 */
    SYS_INIT_BSP = 1U << 2,    /* BSP失败 */
    SYS_INIT_TASKS = 1U << 3   /* 任务注册失败 */
} SysInit_Error;
#endif /* SYS_TYPES_H */
