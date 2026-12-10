/**************************************************************************
 * @Function name  : bsp_led.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-10 14:52:19
 * @Description    : LED逻辑控制接口
 **************************************************************************/
#ifndef BSP_LED_H
#define BSP_LED_H
#include "fw_types.h"

/* LED逻辑编号，实际数量见BOARD_LED_COUNT */
typedef enum
{
    BSP_LED_0 = 0, /* 主状态灯 */
    BSP_LED_COUNT  /* 编号上限，不是LED */
} BspLed_Id;

bool BspLed_Init(void);
bool BspLed_SetState(BspLed_Id id, bool on);
bool BspLed_GetState(BspLed_Id id, bool *on);
bool BspLed_Toggle(BspLed_Id id);
#endif /* BSP_LED_H */
