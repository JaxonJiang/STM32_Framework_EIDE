/**************************************************************************
 * @Function name  : bsp_key_filter.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 按键消抖状态与接口
 **************************************************************************/
#ifndef BSP_KEY_FILTER_H
#define BSP_KEY_FILTER_H
#include "fw_types.h"

/* BSP 内部的纯消抖逻辑，允许 PC 测试，不包含芯片类型。 */
/* 单键消抖状态，主循环独占 */
typedef struct
{
    bool stable;          /* 已确认状态 */
    bool candidate;       /* 候选状态 */
    bool pressed_event;   /* 待消费按下事件 */
    uint32_t changed_ms;  /* 候选变化时刻(ms) */
} BspKeyFilter;

/**
 * @brief: 消抖状态初始化
 * @param {BspKeyFilter *} filter 有效消抖状态，非NULL
 * @param {bool} pressed true按下，false释放
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 */
void BspKeyFilter_Init(BspKeyFilter *filter, bool pressed, uint32_t now_ms);
/**
 * @brief: 推进按键稳定时间判断
 * @param {BspKeyFilter *} filter 有效消抖状态，非NULL
 * @param {bool} pressed true按下，false释放
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 * @note: 非阻塞；仅确认按下沿时产生事件
 */
void BspKeyFilter_Update(BspKeyFilter *filter, bool pressed, uint32_t now_ms);
/**
 * @brief: 取走一次按下事件
 * @param {BspKeyFilter *} filter 有效消抖状态，非NULL
 * @return {bool} true有新事件；false无
 * @note: 多个未消费事件合并为一个标记
 */
bool BspKeyFilter_TakePressed(BspKeyFilter *filter);
#endif /* BSP_KEY_FILTER_H */
