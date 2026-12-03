/**************************************************************************
 * @Function name  : bsp_uart.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : UART编号、统计与收发接口
 **************************************************************************/
#ifndef BSP_UART_H
#define BSP_UART_H
#include "fw_types.h"

/* UART有效按键下标，受FW_UART_INSTANCES限制 */
/* UART有效按键下标，受FW_UART_INSTANCES限制 */
/* UART逻辑编号，受FW_UART_INSTANCES限制 */
typedef enum
{
    BSP_UART_1 = 0,  /* USART1，默认调试口 */
    BSP_UART_2,      /* USART2，需独立初始化 */
    BSP_UART_3,      /* USART3，需独立初始化 */
    BSP_UART_COUNT   /* 编号上限，不是实例 */
} BspUart_Id;
/* 单路UART统计，通过接口读取副本 */
typedef struct
{
    uint32_t rx_overflows;       /* 接收队列满丢弃字节数 */
    uint32_t rx_errors;          /* ORE/NE/FE错误处理次数 */
    uint32_t tx_rejected_bytes;  /* 未接受的发送字节数 */
} BspUart_Stats;

/**
 * @brief: 串口初始化
 * @param {BspUart_Id} id 逻辑编号
 * @param {uint32_t} baud_rate 波特率，1200～1000000 bit/s
 * @return {bool} true成功；false参数错误、重复初始化或缓冲失败
 * @note: 主循环初始化；固定8N1，无重映射
 */
bool BspUart_Init(BspUart_Id id, uint32_t baud_rate);
/* 非阻塞，复制到静态队列，返回实际接收字节数；可返回部分长度。 */
/**
 * @brief: 复制数据到发送队列
 * @param {BspUart_Id} id 逻辑编号
 * @param {const uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} length 请求字节数
 * @return {size_t} 实际入队字节数，可少于length
 * @note: 主循环调用；队列满立即返回，单次最多处理缓冲容量字节
 */
size_t BspUart_Write(BspUart_Id id, const uint8_t *data, size_t length);
/**
 * @brief: 从接收队列读取数据
 * @param {BspUart_Id} id 逻辑编号
 * @param {uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} capacity 缓冲容量(byte)
 * @return {size_t} 实际读取字节数，无数据为0
 * @note: 主循环单一消费者；单次最多读取缓冲容量字节
 */
size_t BspUart_Read(BspUart_Id id, uint8_t *data, size_t capacity);
/**
 * @brief: 检查物理发送是否完成
 * @param {BspUart_Id} id 逻辑编号
 * @return {bool} true完成；false忙或串口无效
 * @note: 队列空且TC置位才算完成
 */
bool BspUart_IsTxIdle(BspUart_Id id);
/**
 * @brief: 读取串口统计副本
 * @param {BspUart_Id} id 逻辑编号
 * @param {BspUart_Stats *} stats 统计输出指针
 * @return {bool} true成功；false串口或指针无效
 * @note: 短临界区复制
 */
bool BspUart_GetStats(BspUart_Id id, BspUart_Stats *stats);
/**
 * @brief: 处理接收、发送与错误中断
 * @param {BspUart_Id} id 逻辑编号
 * @return {NULL}
 * @note: 仅ISR调用，不解析业务或打印
 */
void BspUart_IrqHandler(BspUart_Id id);
#endif /* BSP_UART_H */
