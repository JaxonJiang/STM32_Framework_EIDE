/**************************************************************************
 * @Function name  : bsp_led.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : LED逻辑控制接口
 **************************************************************************/
#ifndef BSP_LED_H
#define BSP_LED_H
#include "fw_types.h"

/* LED有效按键下标，实际数量见BOARD_LED_COUNT */
/* LED有效按键下标，实际数量见BOARD_LED_COUNT */
/* LED逻辑编号，实际数量见BOARD_LED_COUNT */
typedef enum
{
    BSP_LED_0 = 0,  /* 主状态灯 */
    BSP_LED_1,      /* 第二灯，依板型配置 */
    BSP_LED_COUNT   /* 编号上限，不是LED */
} BspLed_Id;
/**
 * @brief: LED初始化
 * @return {bool} true配置流程完成
 * @note: 先预置熄灭电平再切输出模式
 */
bool BspLed_Init(void);
/**
 * @brief: 设置LED亮灭
 * @param {BspLed_Id} id 逻辑编号
 * @param {bool} on true亮，false灭
 * @return {bool} true成功；false未初始化或编号无效
 */
bool BspLed_SetState(BspLed_Id id, bool on);
/**
 * @brief: 读取LED逻辑状态
 * @param {BspLed_Id} id 逻辑编号
 * @param {bool *} on 亮灭状态输出指针
 * @return {bool} true成功；false编号或指针无效、未初始化
 * @note: 读取输出锁存值，不检测实际发光
 */
bool BspLed_GetState(BspLed_Id id, bool *on);
/**
 * @brief: 翻转LED状态
 * @param {BspLed_Id} id 逻辑编号
 * @return {bool} true成功；falseLED不可用
 */
bool BspLed_Toggle(BspLed_Id id);
#endif /* BSP_LED_H */
