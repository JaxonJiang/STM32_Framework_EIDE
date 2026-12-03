/**************************************************************************
 * @Function name  : bsp.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : LED、按键和默认串口初始化
 **************************************************************************/
#include "bsp.h"
#include "bsp_led.h"
#include "bsp_key.h"
#include "bsp_uart.h"
#include "board_config.h"

/**
 * @brief: 板级初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {bool} true全部成功；false至少一项失败
 */
bool Bsp_Init(uint32_t now_ms)
{
    bool led_ok = BspLed_Init();                /* LED */
    bool key_ok = BspKey_Init(now_ms);          /* 按键 */
    bool uart_ok = BspUart_Init(BSP_UART_1, BOARD_UART_BAUD_RATE); /* 调试串口 */
    return led_ok && key_ok && uart_ok;
}
