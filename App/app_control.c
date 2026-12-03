/**************************************************************************
 * @Function name  : app_control.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用命令队列与状态切换
 **************************************************************************/
#include "app_control.h"
#include "app_demo.h"
#include "sys_state.h"
#include "ring_buffer.h"

/* 主循环内的8字节命令存储，每个AppCommand编码占一个字节 */
static uint8_t command_storage[8];
/* 应用命令FIFO，按键/Console投递，100ms应用任务消费 */
static RingBuffer commands;

/**
 * @brief: 应用控制初始化
 * @return {NULL}
 */
void AppControl_Init(void)
{
    (void)RingBuffer_Init(&commands, command_storage, sizeof(command_storage));
}

/**
 * @brief: 将应用命令入队
 * @param {AppCommand} command 输入字符或应用命令
 * @return {bool} true已入队；false命令无效或队列满
 * @note: 入队成功不代表状态转换成功
 */
bool AppControl_PostCommand(AppCommand command)
{
    /* NONE不是可执行命令，超过末尾也不是有效枚举 */
    if ((command <= APP_COMMAND_NONE) || (command > APP_COMMAND_LOAD))
    {
        return false;
    }
    return RingBuffer_Push(&commands, (uint8_t)command);
}

/**
 * @brief: 执行一条应用命令
 * @param {AppCommand} command 输入字符或应用命令
 * @return {NULL}
 */
static void ExecuteCommand(AppCommand command)
{
    switch (command)
    {
    /* 每次按下只推进一个状态：IDLE->RUNNING->STOP->IDLE */
    case APP_COMMAND_TOGGLE:
        if (SysState_Get() == SYS_STATE_RUNNING) { (void)SysState_Stop(); }
        else if (SysState_Get() == SYS_STATE_STOP) { (void)SysState_ResetStop(); }
        else if (SysState_Get() == SYS_STATE_IDLE) { (void)SysState_Start(true); }
        break;
    case APP_COMMAND_START:
        (void)SysState_Start(true);
        break;
    case APP_COMMAND_STOP:
        (void)SysState_Stop();
        break;
    case APP_COMMAND_RESET:
        (void)SysState_ResetStop();
        break;
    case APP_COMMAND_FAULT:
        (void)SysState_RaiseFault(APP_FAULT_DEMO);
        break;
    /* 仅清演示故障，确认后回待机 */
    /* 只清演示故障位并显式确认 */
    case APP_COMMAND_CLEAR:
        /* 仅清演示故障，确认后回待机 */
        (void)SysState_ClearFault(APP_FAULT_DEMO);
        (void)SysState_AcknowledgeFault();
        break;
    case APP_COMMAND_LOAD:
        AppDemo_RequestLoad();
        break;
    default:
        break;
    }
}

/**
 * @brief: 有界消费命令队列
 * @return {NULL}
 * @note: 每轮最多处理队列容量次
 */
void AppControl_Update(void)
{
    uint8_t value;
    /* 每轮最多消费队列容量次，持续输入不能让本任务无限占用主循环 */
    size_t budget = sizeof(command_storage);
    while ((budget != 0U) && RingBuffer_Pop(&commands, &value))
    {
        ExecuteCommand((AppCommand)value);
        --budget;
    }
}
