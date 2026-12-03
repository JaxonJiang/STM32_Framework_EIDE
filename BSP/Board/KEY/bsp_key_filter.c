/**************************************************************************
 * @Function name  : bsp_key_filter.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 非阻塞按键消抖
 **************************************************************************/
#include "bsp_key_filter.h"
#include "system_config.h"

/**
 * @brief: 消抖状态初始化
 * @param {BspKeyFilter *} filter 有效消抖状态，非NULL
 * @param {bool} pressed true按下，false释放
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 */
void BspKeyFilter_Init(BspKeyFilter *filter, bool pressed, uint32_t now_ms)
{
    filter->stable = pressed;
    filter->candidate = pressed;
    filter->pressed_event = false;
    filter->changed_ms = now_ms;
}

/**
 * @brief: 推进按键稳定时间判断
 * @param {BspKeyFilter *} filter 有效消抖状态，非NULL
 * @param {bool} pressed true按下，false释放
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 * @note: 非阻塞；仅确认按下沿时产生事件
 */
void BspKeyFilter_Update(BspKeyFilter *filter, bool pressed, uint32_t now_ms)
{
    /* 原始值变化，重新计算稳定时间 */
    if (pressed != filter->candidate)
    {
        filter->candidate = pressed;
        filter->changed_ms = now_ms;
    }
    /* 稳定达到消抖时间后才确认状态 */
    else if ((pressed != filter->stable) &&
             ((uint32_t)(now_ms - filter->changed_ms) >= SYSTEM_KEY_DEBOUNCE_MS))
    {
        filter->stable = pressed;
        /* 只在新确认的按下沿锁存事件 */
        if (pressed) { filter->pressed_event = true; }
    }
}

/**
 * @brief: 取走一次按下事件
 * @param {BspKeyFilter *} filter 有效消抖状态，非NULL
 * @return {bool} true有新事件；false无
 * @note: 多个未消费事件合并为一个标记
 */
bool BspKeyFilter_TakePressed(BspKeyFilter *filter)
{
    bool event = filter->pressed_event;
    /* 先取副本再清标记，保证同一个按下事件只被上层消费一次 */
    filter->pressed_event = false;
    return event;
}
