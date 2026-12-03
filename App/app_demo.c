/**************************************************************************
 * @Function name  : app_demo.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 有界计算负载演示
 **************************************************************************/
#include "app_demo.h"
#include "app_config.h"
#include "fw_types.h"

/* 主循环独占的一次性负载请求标记 */
static bool load_pending;

/**
 * @brief: 请求一次计算负载
 * @return {NULL}
 * @note: 仅APP_DEMO_ENABLE=1时有效
 */
void AppDemo_RequestLoad(void)
{
#if APP_DEMO_ENABLE
    load_pending = true;
#endif
}

/**
 * @brief: 执行待处理的有界负载
 * @return {NULL}
 * @note: 仅演示使用，会延迟后续任务
 */
void AppDemo_Update(void)
{
    /* 只有显式请求才执行一次演示，之后清标记 */
    if (load_pending)
    {
#if APP_DEMO_ENABLE
        uint32_t i;
        /* 保留有界计算副作用，避免优化器把演示循环整体删除 */
        volatile uint32_t checksum = 1U;
        for (i = 0U; i < APP_DEMO_LOAD_ITERATIONS; ++i)
        {
            checksum = checksum * 1664525U + 1013904223U;
        }
        (void)checksum;
#endif
        load_pending = false;
    }
}
