/**************************************************************************
 * @Function name  : stdio_port.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 标准输入输出回调桥接
 **************************************************************************/
#include "stdio_port.h"

/* 初始化时绑定的写回调，缺省NULL */
static StdioPort_Writer output_writer;
/* 初始化时绑定的读回调，缺省NULL */
static StdioPort_Reader input_reader;

/**
 * @brief: 绑定标准流回调
 * @param {StdioPort_Writer} writer 非阻塞写回调，可为NULL
 * @param {StdioPort_Reader} reader 非阻塞读回调，可为NULL
 * @return {NULL}
 * @note: 仅初始化时绑定；回调须非阻塞
 */
void StdioPort_SetIo(StdioPort_Writer writer, StdioPort_Reader reader)
{
    output_writer = writer;
    input_reader = reader;
}

/**
 * @brief: 调用标准输出回调
 * @param {const uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} length 请求字节数
 * @return {size_t} 实际接受字节数；未绑定为0
 */
size_t StdioPort_Write(const uint8_t *data, size_t length)
{
    /* 未绑定时返回0，让上层识别未接受 */
    return (output_writer == NULL) ? 0U : output_writer(data, length);
}

/**
 * @brief: 调用标准输入回调
 * @param {uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} capacity 缓冲容量(byte)
 * @return {size_t} 实际读取字节数；未绑定为0
 */
size_t StdioPort_Read(uint8_t *data, size_t capacity)
{
    /* 未绑定输入时立即返回0，不等待设备或用户输入 */
    return (input_reader == NULL) ? 0U : input_reader(data, capacity);
}
