/**************************************************************************
 * @Function name  : bsp_uart.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : UART中断收发与静态缓冲
 **************************************************************************/
#include "bsp_uart.h"
#include "board_config.h"
#include "compiler_port.h"
#include "ring_buffer.h"
#include "system_config.h"

/* UART只读硬件映射 */
typedef struct
{
    USART_TypeDef *uart;  /* USART基址 */
    GPIO_TypeDef *port;   /* TX/RX所在GPIO */
    uint16_t tx_pin;      /* TX引脚 */
    uint16_t rx_pin;      /* RX引脚 */
    uint32_t gpio_clock;  /* GPIO时钟位 */
    uint32_t uart_clock;  /* USART时钟位 */
    IRQn_Type irq;        /* NVIC中断号 */
} UartHardware;

/* UART状态，主循环与ISR通过临界区共享 */
typedef struct
{
    RingBuffer rx;                                /* 接收队列：ISR写，主循环读 */
    RingBuffer tx;                                /* 发送队列：主循环写，ISR读 */
    uint8_t rx_storage[SYSTEM_UART_BUFFER_SIZE];  /* RX静态存储 */
    uint8_t tx_storage[SYSTEM_UART_BUFFER_SIZE];  /* TX静态存储 */
    BspUart_Stats stats;                          /* 本路统计 */
    bool initialized;                             /* 初始化完成标志 */
} UartInstance;

/* 每路独立映射硬件 */
static const UartHardware hardware[FW_UART_INSTANCES] = {
    {USART1, BOARD_UART1_PORT, BOARD_UART1_TX_PIN, BOARD_UART1_RX_PIN,
     BOARD_UART1_GPIO_CLOCK, RCC_APB2Periph_USART1, USART1_IRQn},
#if FW_UART_INSTANCES > 1
    {USART2, BOARD_UART2_PORT, BOARD_UART2_TX_PIN, BOARD_UART2_RX_PIN,
     BOARD_UART2_GPIO_CLOCK, RCC_APB1Periph_USART2, USART2_IRQn},
#endif
#if FW_UART_INSTANCES > 2
    {USART3, BOARD_UART3_PORT, BOARD_UART3_TX_PIN, BOARD_UART3_RX_PIN,
     BOARD_UART3_GPIO_CLOCK, RCC_APB1Periph_USART3, USART3_IRQn}
#endif
};
/* 每路独立RX/TX存储与统计 */
static UartInstance instances[FW_UART_INSTANCES];

/**
 * @brief: 检查编号及初始化状态
 * @param {BspUart_Id} id 逻辑编号
 * @return {bool} true有效；false不可用
 */
static bool IsValid(BspUart_Id id)
{
    /* 先用目标实际预留数量检查范围，短路后才访问实例 */
    return ((unsigned)id < FW_UART_INSTANCES) && instances[id].initialized;
}

/**
 * @brief: 缓冲区初始化
 * @param {UartInstance *} instance 当前串口实例
 * @return {bool} true成功；false队列绑定失败
 * @note: 必须早于开启中断
 */
static bool Uart_Buffer_Init(UartInstance *instance)
{
    /* 收发队列均须就绪 */
    if (!RingBuffer_Init(&instance->rx, instance->rx_storage, SYSTEM_UART_BUFFER_SIZE) ||
        !RingBuffer_Init(&instance->tx, instance->tx_storage, SYSTEM_UART_BUFFER_SIZE))
    {
        return false;
    }
    return true;
}

/**
 * @brief: 外设时钟初始化
 * @param {BspUart_Id} id 逻辑编号
 * @param {const UartHardware *} hw 有效硬件配置
 * @return {NULL}
 */
static void Uart_Clock_Init(BspUart_Id id, const UartHardware *hw)
{
    RCC_APB2PeriphClockCmd(hw->gpio_clock, ENABLE);
    /* USART1在APB2，USART2/3在APB1 */
    if (id == BSP_UART_1)
    {
        RCC_APB2PeriphClockCmd(hw->uart_clock, ENABLE);
    }
    else
    {
        RCC_APB1PeriphClockCmd(hw->uart_clock, ENABLE);
    }
}

/**
 * @brief: 串口引脚配置
 * @param {const UartHardware *} hw 有效硬件配置
 * @return {NULL}
 */
static void Uart_GPIO_Init(const UartHardware *hw)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = hw->tx_pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_Init(hw->port, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = hw->rx_pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(hw->port, &GPIO_InitStructure);
}

/**
 * @brief: 串口参数配置
 * @param {const UartHardware *} hw 有效硬件配置
 * @param {uint32_t} baud_rate 波特率(bit/s)
 * @return {NULL}
 */
static void Uart_USART_Init(const UartHardware *hw, uint32_t baud_rate)
{
    USART_InitTypeDef USART_InitStructure;

    USART_StructInit(&USART_InitStructure);
    USART_InitStructure.USART_BaudRate = baud_rate;
    USART_Init(hw->uart, &USART_InitStructure);
}

/**
 * @brief: 串口中断配置
 * @param {const UartHardware *} hw 有效硬件配置
 * @return {NULL}
 * @note: 队列及initialized就绪后调用
 */
static void Uart_NVIC_Init(const UartHardware *hw)
{
    NVIC_SetPriority(hw->irq, 6U);
    NVIC_EnableIRQ(hw->irq);
}

/**
 * @brief: 串口使能
 * @param {const UartHardware *} hw 有效硬件配置
 * @return {NULL}
 * @note: TXE中断在数据入队后开启
 */
static void Uart_Enable(const UartHardware *hw)
{
    USART_ITConfig(hw->uart, USART_IT_RXNE, ENABLE);
    USART_ITConfig(hw->uart, USART_IT_ERR, ENABLE);
    USART_Cmd(hw->uart, ENABLE);
}

/**
 * @brief: 串口初始化
 * @param {BspUart_Id} id 逻辑编号
 * @param {uint32_t} baud_rate 波特率，1200～1000000 bit/s
 * @return {bool} true成功；false参数错误、重复初始化或缓冲失败
 * @note: 主循环初始化；固定8N1，无重映射
 */
bool BspUart_Init(BspUart_Id id, uint32_t baud_rate)
{
    const UartHardware *hw;
    UartInstance *instance;
    /* 限制实例和本驱动支持的波特率范围 */
    if (((unsigned)id >= FW_UART_INSTANCES) || (baud_rate < 1200U) ||
        (baud_rate > 1000000U))
    {
        return false;
    }
    hw = &hardware[id];
    instance = &instances[id];
    /* 拒绝重复初始化，保留收发数据 */
    if (instance->initialized) { return false; }
    /* 缓冲失败时不启用硬件 */
    if (!Uart_Buffer_Init(instance))
    {
        return false;
    }

    Uart_Clock_Init(id, hw);                    /* 外设时钟 */
    Uart_GPIO_Init(hw);                         /* TX/RX引脚 */
    Uart_USART_Init(hw, baud_rate);             /* 通信参数 */

    /* 实例就绪后再开放中断 */
    instance->initialized = true;
    Uart_NVIC_Init(hw);                         /* 中断通道 */
    Uart_Enable(hw);                            /* 启用串口 */
    return true;
}

/**
 * @brief: 复制数据到发送队列
 * @param {BspUart_Id} id 逻辑编号
 * @param {const uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} length 请求字节数
 * @return {size_t} 实际入队字节数，可少于length
 * @note: 主循环调用；队列满立即返回，单次最多处理缓冲容量字节
 */
size_t BspUart_Write(BspUart_Id id, const uint8_t *data, size_t length)
{
    size_t accepted = 0U;
    uint32_t previous;
    /* 非零发送长度必须有有效源缓冲 */
    if (!IsValid(id) || ((data == NULL) && (length != 0U))) { return 0U; }
    /* 每次入队使用短临界区 */
    while (accepted < length)
    {
        bool pushed;
        previous = Compiler_EnterCritical();
        pushed = RingBuffer_Push(&instances[id].tx, data[accepted]);
        /* 有新数据后重新打开TXE中断 */
        if (pushed) { USART_ITConfig(hardware[id].uart, USART_IT_TXE, ENABLE); }
        Compiler_ExitCritical(previous);
        /* 队列满即返回，不等待空位 */
        if (!pushed) { break; }
        ++accepted;
        /* 限制单次入队量，避免持续占用主循环 */
        if (accepted >= SYSTEM_UART_BUFFER_SIZE) { break; }
    }
    previous = Compiler_EnterCritical();
    instances[id].stats.tx_rejected_bytes += (uint32_t)(length - accepted);
    Compiler_ExitCritical(previous);
    return accepted;
}

/**
 * @brief: 从接收队列读取数据
 * @param {BspUart_Id} id 逻辑编号
 * @param {uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} capacity 缓冲容量(byte)
 * @return {size_t} 实际读取字节数，无数据为0
 * @note: 主循环单一消费者；单次最多读取缓冲容量字节
 */
size_t BspUart_Read(BspUart_Id id, uint8_t *data, size_t capacity)
{
    size_t count = 0U;
    /* 非零接收容量必须提供可写缓冲 */
    if (!IsValid(id) || ((data == NULL) && (capacity != 0U))) { return 0U; }
    while ((count < capacity) && (count < SYSTEM_UART_BUFFER_SIZE))
    {
        uint32_t previous = Compiler_EnterCritical();
        bool popped = RingBuffer_Pop(&instances[id].rx, &data[count]);
        Compiler_ExitCritical(previous);
        /* 无数据立即返回 */
        if (!popped) { break; }
        ++count;
    }
    return count;
}

/**
 * @brief: 检查物理发送是否完成
 * @param {BspUart_Id} id 逻辑编号
 * @return {bool} true完成；false忙或串口无效
 * @note: 队列空且TC置位才算完成
 */
bool BspUart_IsTxIdle(BspUart_Id id)
{
    bool idle;
    uint32_t previous;
    /* 拒绝未就绪或无效编号 */
    if (!IsValid(id)) { return false; }
    previous = Compiler_EnterCritical();
    /* 队列空不代表发送结束，还需检查TC */
    idle = (RingBuffer_Count(&instances[id].tx) == 0U) &&
           ((hardware[id].uart->SR & USART_SR_TC) != 0U);
    Compiler_ExitCritical(previous);
    return idle;
}

/**
 * @brief: 读取串口统计副本
 * @param {BspUart_Id} id 逻辑编号
 * @param {BspUart_Stats *} stats 统计输出指针
 * @return {bool} true成功；false串口或指针无效
 * @note: 短临界区复制
 */
bool BspUart_GetStats(BspUart_Id id, BspUart_Stats *stats)
{
    uint32_t previous;
    /* 临界区复制，避免ISR更新时读到混合值 */
    if (!IsValid(id) || (stats == NULL)) { return false; }
    previous = Compiler_EnterCritical();
    *stats = instances[id].stats;
    Compiler_ExitCritical(previous);
    return true;
}

/**
 * @brief: 处理接收、发送与错误中断
 * @param {BspUart_Id} id 逻辑编号
 * @return {NULL}
 * @note: 仅ISR调用，不解析业务或打印
 */
void BspUart_IrqHandler(BspUart_Id id)
{
    USART_TypeDef *uart;
    uint32_t status;
    uint8_t value;
    /* 拒绝未就绪或无效编号 */
    if (!IsValid(id)) { return; }
    uart = hardware[id].uart;
    status = uart->SR;
    if ((status & (USART_SR_RXNE | USART_SR_ORE | USART_SR_NE | USART_SR_FE)) != 0U)
    {
        /* 先读SR再读DR清标志，队列满也要读 */
        value = (uint8_t)uart->DR;
        /* 错误字节丢弃并计数 */
        if ((status & (USART_SR_ORE | USART_SR_NE | USART_SR_FE)) != 0U)
        {
            ++instances[id].stats.rx_errors;
        }
        /* 接收队列满，丢弃新字节并计数 */
        else if (!RingBuffer_Push(&instances[id].rx, value))
        {
            ++instances[id].stats.rx_overflows;
        }
    }
    /* 同时检查TXE与中断使能，避免误处理 */
    if (((status & USART_SR_TXE) != 0U) && ((uart->CR1 & USART_CR1_TXEIE) != 0U))
    {
        if (RingBuffer_Pop(&instances[id].tx, &value)) { uart->DR = value; }
        /* 队列空时关闭TXE，防止空转中断 */
        else { USART_ITConfig(uart, USART_IT_TXE, DISABLE); }
    }
}
