/**************************************************************************
 * @Function name  : bsp.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 集中初始化板级硬件
 **************************************************************************/
#include "bsp.h"
#include "bsp_led.h"
/**
 * @brief: 板级硬件初始化
 * @return {bool} true成功；false失败
 */
bool Bsp_Init(void)
{
    bool led_ok = BspLed_Init(); /* LED */

    return led_ok;
}
