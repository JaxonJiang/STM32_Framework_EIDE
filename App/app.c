/**************************************************************************
 * @Function name  : app.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用初始化、命令绑定与错误记录
 **************************************************************************/
#include "app.h"
#include "app_tasks.h"
#include "app_control.h"
#include "bsp.h"
#include "bsp_uart.h"
#include "stdio_port.h"
#include "sys_time.h"
#include "sys_state.h"
#include "sys_types.h"
#include "sys_monitor.h"
#include "scheduler.h"
#include "system_clock.h"
#include "indicator_service.h"
#include "console_service.h"

/**
 * @brief: 写入USART1发送队列
 * @param {const uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} length 请求字节数
 * @return {size_t} 实际入队字节数；队列拥塞时可能小于length
 */
static size_t WriteConsole(const uint8_t *data, size_t length)
{
    return BspUart_Write(BSP_UART_1, data, length);
}

/**
 * @brief: 读取USART1接收队列
 * @param {uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} capacity 缓冲容量(byte)
 * @return {size_t} 实际读取字节数，暂时无数据时返回0
 */
static size_t ReadConsole(uint8_t *data, size_t capacity)
{
    return BspUart_Read(BSP_UART_1, data, capacity);
}

/**
 * @brief: 将串口字符转换为应用请求
 * @param {char} command 输入字符或应用命令
 * @return {bool} true：命令已入队；false：字符未知或队列已满
 * @note: 只投递请求，状态由应用任务更新
 */
static bool HandleConsoleCommand(char command)
{
    AppCommand request = APP_COMMAND_NONE;
    switch (command)
    {
    case 's': request = APP_COMMAND_START; break;
    case 'x': request = APP_COMMAND_STOP; break;
    case 'r': request = APP_COMMAND_RESET; break;
    case 'f': request = APP_COMMAND_FAULT; break;
    case 'c': request = APP_COMMAND_CLEAR; break;
    case 'l': request = APP_COMMAND_LOAD; break;
    default: break;
    }
    /* 只有已识别命令才入队 */
    if (request != APP_COMMAND_NONE)
    {
        return AppControl_PostCommand(request);
    }
    return false;
}

/**
 * @brief: 应用上下文初始化
 * @return {NULL}
 */
static void App_Context_Init(void)
{
    SysState_Init();                            /* 系统状态 */
    Scheduler_Init();                           /* 任务调度 */
    AppControl_Init();                          /* 命令队列 */
}

/**
 * @brief: 系统基础初始化
 * @param {uint32_t *} errors 累计错误位，非NULL
 * @return {NULL}
 */
static void App_System_Init(uint32_t *errors)
{
    /* 时钟失败后仍尝试用实际频率建立诊断时基。 */
    if (!SystemClock_Init())
    {
        *errors |= SYS_INIT_CLOCK;
    }
    if (!SysTime_Init(SystemClock_GetHz()))
    {
        *errors |= SYS_INIT_TIME;
    }
}

/**
 * @brief: 板级初始化
 * @param {uint32_t *} errors 累计错误位，非NULL
 * @return {NULL}
 */
static void App_Bsp_Init(uint32_t *errors)
{
    if (!Bsp_Init(SysTime_GetMs()))
    {
        *errors |= SYS_INIT_BSP;
    }
}

/**
 * @brief: 服务初始化
 * @return {NULL}
 */
static void App_Services_Init(void)
{
    StdioPort_SetIo(WriteConsole, ReadConsole); /* 标准输入输出 */
    IndicatorService_Init(SysTime_GetMs());     /* 指示灯 */
    ConsoleService_Init(HandleConsoleCommand);  /* 串口命令与诊断 */
}

/**
 * @brief: 任务初始化
 * @param {uint32_t *} errors 累计错误位，非NULL
 * @return {NULL}
 */
static void App_Tasks_Init(uint32_t *errors)
{
    /* 时基或BSP失败时跳过；仅时钟失败仍保留诊断任务。 */
    if ((*errors & (SYS_INIT_TIME | SYS_INIT_BSP)) != 0U)
    {
        return;
    }
    if (!AppTasks_Register())
    {
        *errors |= SYS_INIT_TASKS;
    }
}

/**
 * @brief: 初始化结果处理
 * @param {uint32_t} errors 累计错误位
 * @return {bool} true待机就绪；false初始化失败
 */
static bool App_InitComplete(uint32_t errors)
{
    SysMonitor_RecordInitError(errors);
    if (errors != SYS_INIT_OK)
    {
        (void)SysState_RaiseFault(APP_FAULT_INIT);
        return false;
    }
    return SysState_CompleteInit(true);
}

/**
 * @brief: 应用初始化
 * @return {bool} true成功；false初始化失败
 * @note: 仅启动时调用
 */
bool App_Init(void)
{
    uint32_t errors = SYS_INIT_OK;

    App_Context_Init();                         /* 状态、调度器、命令队列 */
    App_System_Init(&errors);                   /* 时钟与时基 */
    App_Bsp_Init(&errors);                      /* 板级硬件 */
    App_Services_Init();                        /* 指示灯、串口服务 */
    App_Tasks_Init(&errors);                    /* 周期任务 */
    return App_InitComplete(errors);            /* 汇总初始化结果 */
}
