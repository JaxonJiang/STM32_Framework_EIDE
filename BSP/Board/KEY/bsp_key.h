/**************************************************************************
 * @Function name  : bsp_key.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 按键扫描与事件接口
 **************************************************************************/
#ifndef BSP_KEY_H
#define BSP_KEY_H
#include "fw_types.h"

/* 按键有效按键下标 */
/* 按键有效按键下标 */
/* 按键逻辑编号 */
typedef enum
{
    BSP_KEY_UP = 0,  /* 上方向键，依板型配置 */
    BSP_KEY_0,       /* 主控制按键 */
    BSP_KEY_1,       /* 辅助键，依板型配置 */
    BSP_KEY_COUNT    /* 编号上限，不是按键 */
} BspKey_Id;
/**
 * @brief: 按键初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {bool} true配置流程完成
 * @note: 上电按住不生成事件
 */
bool BspKey_Init(uint32_t now_ms);
/**
 * @brief: 采样按键并推进消抖
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 */
void BspKey_Update(uint32_t now_ms);
/**
 * @brief: 读取并清除按下事件
 * @param {BspKey_Id} id 逻辑编号
 * @return {bool} true有事件；false无事件或按键不可用
 * @note: 事件只消费一次，长按不重复
 */
bool BspKey_TakePressed(BspKey_Id id);
#endif /* BSP_KEY_H */
