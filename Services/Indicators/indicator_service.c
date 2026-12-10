/**************************************************************************
 * @Function name  : indicator_service.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 非阻塞控制单颗LED闪烁
 **************************************************************************/
#include "indicator_service.h"
#include "bsp_led.h"
#include "app_config.h"
static uint32_t last_toggle_ms; /* 主循环保存上次翻转时刻 */
/**
 * @brief: 设置LED计时起点
 * @param {uint32_t} now_ms 当前时间，ms
 * @return {NULL}
 */
void IndicatorService_Init(uint32_t now_ms)
{
    last_toggle_ms = now_ms;
}
/**
 * @brief: 检查并更新LED闪烁
 * @param {uint32_t} now_ms 当前时间，ms
 * @return {NULL}
 */
void IndicatorService_Update(uint32_t now_ms)
{
    if ((uint32_t)(now_ms - last_toggle_ms) >= APP_LED_NORMAL_INTERVAL_MS)
    {
        if (BspLed_Toggle(BSP_LED_0)) { last_toggle_ms = now_ms; }
    }
}
