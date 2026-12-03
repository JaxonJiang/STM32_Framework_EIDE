/**************************************************************************
 * @Function name  : ring_buffer.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 静态字节环形队列
 **************************************************************************/
#include "ring_buffer.h"

/**
 * @brief: 环形队列初始化
 * @param {RingBuffer *} buffer 队列对象
 * @param {uint8_t *} storage 外部存储，使用期间须有效
 * @param {size_t} capacity 容量(byte)，必须大于0
 * @return {bool} true成功；false对象、存储或容量无效
 * @note: 存储生命周期覆盖队列使用期
 */
bool RingBuffer_Init(RingBuffer *buffer, uint8_t *storage, size_t capacity)
{
    /* 对象、外部存储和非零容量都必须有效 */
    if ((buffer == NULL) || (storage == NULL) || (capacity == 0U))
    {
        return false;
    }
    buffer->storage = storage;
    buffer->capacity = capacity;
    buffer->head = 0U;
    buffer->tail = 0U;
    buffer->count = 0U;
    return true;
}

/**
 * @brief: 入队一个字节
 * @param {RingBuffer *} buffer 队列对象
 * @param {uint8_t} value 入队字节
 * @return {bool} true成功；false队列无效或已满
 * @note: 共享队列由调用者加锁
 */
bool RingBuffer_Push(RingBuffer *buffer, uint8_t value)
{
    /* 写入前检查绑定状态和剩余空间 */
    if ((buffer == NULL) || (buffer->storage == NULL) ||
        (buffer->capacity == 0U) || (buffer->count >= buffer->capacity))
    {
        return false;
    }
    buffer->storage[buffer->head] = value;
    /* 到存储尾部后绕回0 */
    buffer->head = (buffer->head + 1U) % buffer->capacity;
    ++buffer->count;
    return true;
}

/**
 * @brief: 出队一个字节
 * @param {RingBuffer *} buffer 队列对象
 * @param {uint8_t *} value 出队字节输出，非NULL
 * @return {bool} true成功；false队列无效、空或输出指针无效
 * @note: 失败不修改value；共享时由调用者加锁
 */
bool RingBuffer_Pop(RingBuffer *buffer, uint8_t *value)
{
    /* 读取前检查对象、输出和非空队列 */
    if ((buffer == NULL) || (value == NULL) ||
        (buffer->storage == NULL) || (buffer->count == 0U))
    {
        return false;
    }
    *value = buffer->storage[buffer->tail];
    buffer->tail = (buffer->tail + 1U) % buffer->capacity;
    --buffer->count;
    return true;
}

/**
 * @brief: 读取已用字节数
 * @param {const RingBuffer *} buffer 队列对象
 * @return {size_t} 已用字节数；NULL返回0
 */
size_t RingBuffer_Count(const RingBuffer *buffer)
{
    return (buffer == NULL) ? 0U : buffer->count;
}
