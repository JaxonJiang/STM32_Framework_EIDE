/**************************************************************************
 * @Function name  : stdio_port.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02 16:44:58
 * @Description    : 标准流回调与接口
 **************************************************************************/
#ifndef STDIO_PORT_H
#define STDIO_PORT_H
#include "fw_types.h"

/* 非阻塞写回调，返回实际接受长度 */
typedef size_t (*StdioPort_Writer)(const uint8_t *data, size_t length);
/* 非阻塞读回调，无数据返回0 */
typedef size_t (*StdioPort_Reader)(uint8_t *data, size_t capacity);
/**
 * @brief: 绑定标准流回调
 * @param {StdioPort_Writer} writer 非阻塞写回调，可为NULL
 * @param {StdioPort_Reader} reader 非阻塞读回调，可为NULL
 * @return {NULL}
 * @note: 仅初始化时绑定；回调须非阻塞
 */
void StdioPort_SetIo(StdioPort_Writer writer, StdioPort_Reader reader);
/**
 * @brief: 调用标准输出回调
 * @param {const uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} length 请求字节数
 * @return {size_t} 实际接受字节数；未绑定为0
 */
size_t StdioPort_Write(const uint8_t *data, size_t length);
/**
 * @brief: 调用标准输入回调
 * @param {uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} capacity 缓冲容量(byte)
 * @return {size_t} 实际读取字节数；未绑定为0
 */
size_t StdioPort_Read(uint8_t *data, size_t capacity);
#endif /* STDIO_PORT_H */
