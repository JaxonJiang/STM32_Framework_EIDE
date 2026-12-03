/**************************************************************************
 * @Function name  : fake_board.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : PC硬件替身接口
 **************************************************************************/
#ifndef FAKE_BOARD_H
#define FAKE_BOARD_H
#include "fw_types.h"
extern bool fake_clock_success;
extern bool fake_bsp_success;
extern bool fake_uart_blocked;
extern size_t fake_uart_largest_write;
extern bool fake_led_on;
extern char fake_uart_output[8192];
/**
 * @brief: 注入模拟串口输入
 * @param {const char *} text 以NUL结束的有效文本
 * @return {NULL}
 * @note: 超出128字节截断
 */
void FakeBoard_Receive(const char *text);
/**
 * @brief: 注入一次按键事件
 * @return {NULL}
 */
void FakeBoard_PressKey(void);
#endif
