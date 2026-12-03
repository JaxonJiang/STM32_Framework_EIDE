/**************************************************************************
 * @Function name  : retarget_ac5.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : AC5标准流适配
 **************************************************************************/
#include "stdio_port.h"
#include <stdio.h>

#pragma import(__use_no_semihosting)
/* AC5流对象，handle为占位字段 */
struct __FILE { int handle; };
/* AC5标准输出对象 */
FILE __stdout;
/* AC5标准输入对象 */
FILE __stdin;

/**
 * @brief: 输出一个字符
 * @param {int} ch 字符值
 * @param {FILE *} stream 流对象，本适配不区分
 * @return {int} 成功返回ch，未接受返回EOF
 * @note: 不等待发送完成
 */
int fputc(int ch, FILE *stream)
{
    uint8_t value = (uint8_t)ch;
    (void)stream;
    return (StdioPort_Write(&value, 1U) == 1U) ? ch : EOF;
}

/**
 * @brief: 读取一个字符
 * @param {FILE *} stream 流对象，本适配不区分
 * @return {int} 输入字节；无输入返回EOF
 * @note: 无输入立即返回EOF
 */
int fgetc(FILE *stream)
{
    uint8_t value;
    (void)stream;
    return (StdioPort_Read(&value, 1U) == 1U) ? value : EOF;
}

/**
 * @brief: 返回流错误查询占位值
 * @param {FILE *} stream 流对象，本适配不区分
 * @return {int} 固定0
 * @note: 串口错误通过BspUart_GetStats查询
 */
int ferror(FILE *stream) { (void)stream; return 0; }
/**
 * @brief: 转发字符输出
 * @param {int} ch 字符值
 * @return {NULL}
 */
void _ttywrch(int ch) { (void)fputc(ch, &__stdout); }
/**
 * @brief: 进入运行库终止等待
 * @param {int} status 退出码，未使用
 * @return {NULL} 不返回
 * @note: 终止路径，不返回
 */
void _sys_exit(int status) { (void)status; for (;;) { __asm { WFI } } }
/**
 * @brief: 声明无操作系统命令行
 * @param {char *} cmd 命令行缓冲，未使用
 * @param {int} length 请求字节数
 * @return {char *} NULL
 */
char *_sys_command_string(char *cmd, int length) { (void)cmd; (void)length; return NULL; }
