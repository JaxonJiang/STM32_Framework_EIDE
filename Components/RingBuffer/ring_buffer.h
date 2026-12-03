/**************************************************************************
 * @Function name  : ring_buffer.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 环形队列类型与接口
 **************************************************************************/
#ifndef RING_BUFFER_H
#define RING_BUFFER_H
#include "fw_types.h"

/* 单上下文队列，不内建锁；ISR/主循环共享时由调用者提供临界区。 */
/* 外部存储FIFO，共享访问由调用者保护 */
typedef struct
{
    uint8_t *storage;  /* 外部存储 */
    size_t capacity;   /* 容量(byte)，大于0 */
    size_t head;       /* 下一写入下标 */
    size_t tail;       /* 下一读取下标 */
    size_t count;      /* 已用字节数，区分满空 */
} RingBuffer;

/**
 * @brief: 环形队列初始化
 * @param {RingBuffer *} buffer 队列对象
 * @param {uint8_t *} storage 外部存储，使用期间须有效
 * @param {size_t} capacity 容量(byte)，必须大于0
 * @return {bool} true成功；false对象、存储或容量无效
 * @note: 存储生命周期覆盖队列使用期
 */
bool RingBuffer_Init(RingBuffer *buffer, uint8_t *storage, size_t capacity);
/**
 * @brief: 入队一个字节
 * @param {RingBuffer *} buffer 队列对象
 * @param {uint8_t} value 入队字节
 * @return {bool} true成功；false队列无效或已满
 * @note: 共享队列由调用者加锁
 */
bool RingBuffer_Push(RingBuffer *buffer, uint8_t value);
/**
 * @brief: 出队一个字节
 * @param {RingBuffer *} buffer 队列对象
 * @param {uint8_t *} value 出队字节输出，非NULL
 * @return {bool} true成功；false队列无效、空或输出指针无效
 * @note: 失败不修改value；共享时由调用者加锁
 */
bool RingBuffer_Pop(RingBuffer *buffer, uint8_t *value);
/**
 * @brief: 读取已用字节数
 * @param {const RingBuffer *} buffer 队列对象
 * @return {size_t} 已用字节数；NULL返回0
 */
size_t RingBuffer_Count(const RingBuffer *buffer);
#endif /* RING_BUFFER_H */
