/**************************************************************************
 * @Function name  : bsp.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 基础板级初始化接口
 **************************************************************************/
#ifndef BSP_H
#define BSP_H
#include "fw_types.h"
/**
 * @brief: 板级初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {bool} true全部成功；false至少一项失败
 */
bool Bsp_Init(uint32_t now_ms);
#endif /* BSP_H */
