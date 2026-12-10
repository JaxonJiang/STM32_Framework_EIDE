/**************************************************************************
 * @Function name  : indicator_service.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : LED闪烁接口
 **************************************************************************/
#ifndef INDICATOR_SERVICE_H
#define INDICATOR_SERVICE_H
#include "fw_types.h"
/**
 * @brief: 设置LED计时起点
 * @param {uint32_t} now_ms 当前时间，ms
 * @return {NULL}
 */
void IndicatorService_Init(uint32_t now_ms);
/**
 * @brief: 检查并更新LED闪烁
 * @param {uint32_t} now_ms 当前时间，ms
 * @return {NULL}
 */
void IndicatorService_Update(uint32_t now_ms);
#endif
