/**************************************************************************
 * @Function name  : indicator_service.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 正常慢闪与故障快闪
 **************************************************************************/
#include "indicator_service.h"
#include "bsp_led.h"
#include "app_config.h"

/* 主循环保存上一次翻转/切换模式的时刻(ms) */
static uint32_t last_toggle_ms;
/* 上一次更新的故障模式，用于识别正常/故障切换沿 */
static bool previous_fault;

/**
 * @brief: 指示灯服务初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 */
void IndicatorService_Init(uint32_t now_ms)
{
    last_toggle_ms = now_ms;
    previous_fault = false;
}

/**
 * @brief: 按正常或故障间隔更新LED
 * @param {uint32_t} now_ms 当前时间(ms)
 * @param {bool} fault true故障快闪，false正常慢闪
 * @return {NULL}
 * @note: 模式变化时点亮并重新计时
 */
void IndicatorService_Update(uint32_t now_ms, bool fault)
{
    uint32_t interval = fault ? APP_LED_FAULT_INTERVAL_MS : APP_LED_NORMAL_INTERVAL_MS;
    /* 模式切换先点亮并重建起点，避免故障快闪还要等待旧正常周期结束 */
    if (fault != previous_fault)
    {
        /* 状态切换立即建立确定的指示相位，不等待旧闪烁周期。 */
        (void)BspLed_SetState(BSP_LED_0, true);
        last_toggle_ms = now_ms;
        previous_fault = fault;
    }
    /* 每次任务只检查是否达到翻转间隔，10ms扫描不等于10ms翻转 */
    else if ((uint32_t)(now_ms - last_toggle_ms) >= interval)
    {
        last_toggle_ms = now_ms;
        (void)BspLed_Toggle(BSP_LED_0);
    }
}
