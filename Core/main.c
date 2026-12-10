/**************************************************************************
 * @Function name  : main.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : LED应用入口与调度
 **************************************************************************/
#include "app.h"
#include "scheduler.h"
#include "stm32f10x.h"
/**
 * @brief: 启动并调度LED任务
 * @return {int} 正常不返回
 */
int main(void)
{
    if (!App_Init())
    {
        __disable_irq();
        for (;;) { __WFI(); } /* 启动失败，停止业务；排除原因后复位 */
    }
    for (;;) { Scheduler_Run(); }
}
