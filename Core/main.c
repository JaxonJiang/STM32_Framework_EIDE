/**************************************************************************
 * @Function name  : main.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用入口与主循环调度
 **************************************************************************/
#include "app.h"
#include "scheduler.h"

/**
 * @brief: 初始化应用并持续调度
 * @return {int} 正常不返回
 */
int main(void)
{
    /* 初始化错误由App_Init记录 */
    (void)App_Init();
    for (;;)
    {
        Scheduler_Run();
    }
}
