/**************************************************************************
 * @Function name  : indicator_service.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : LED闪烁服务接口
 **************************************************************************/
#ifndef INDICATOR_SERVICE_H
#define INDICATOR_SERVICE_H
#include "fw_types.h"
/**
 * @brief: 指示灯服务初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 */
void IndicatorService_Init(uint32_t now_ms);
/**
 * @brief: 按正常或故障间隔更新LED
 * @param {uint32_t} now_ms 当前时间(ms)
 * @param {bool} fault true故障快闪，false正常慢闪
 * @return {NULL}
 * @note: 模式变化时点亮并重新计时
 */
void IndicatorService_Update(uint32_t now_ms, bool fault);
#endif /* INDICATOR_SERVICE_H */
