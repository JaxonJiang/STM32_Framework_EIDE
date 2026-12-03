/**************************************************************************
 * @Function name  : console_service.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 串口命令与分批诊断输出
 **************************************************************************/
#include "console_service.h"
#include "bsp_uart.h"
#include "sys_monitor.h"
#include "app_config.h"
#include "version.h"

/* 每次暂存一行，分批发送 */
/* 主循环独占的单行暂存区 */
static char line[224];
/* 当前暂存行的有效字节数，不超过line容量 */
static size_t line_length;
/* 已经被UART接受的字节数 */
static size_t line_offset;
/* 是否还需要构建本轮报告的后续行 */
static bool reporting;
/* 下一行游标：0为系统总览，1起对应排序任务表下标加1 */
static size_t report_index;
/* 旧报告/剩余行未结束时丢弃的新报告请求数 */
static uint32_t dropped_reports;
/* 应用回调未接受的字符数量，包括未知命令及应用队列满 */
static uint32_t rejected_commands;
/* 初始化时由App绑定的命令投递回调，避免服务反向包含App头文件 */
static ConsoleService_CommandSink command_sink;

/**
 * @brief: 追加诊断文本
 * @param {const char *} text 以NUL结束的有效文本
 * @return {NULL}
 */
static void AppendText(const char *text)
{
    while ((*text != '\0') && (line_length < sizeof(line)))
    {
        line[line_length++] = *text++;
    }
}

/**
 * @brief: 追加十进制数字
 * @param {uint64_t} number 待显示数值
 * @return {NULL}
 */
static void AppendNumber(uint64_t number)
{
    /* uint64_t最大十进制数有20位，固定栈数组避免格式化库及堆分配 */
    char digits[20];
    size_t count = 0U;
    do
    {
        digits[count++] = (char)('0' + number % 10U);
        number /= 10U;
    } while ((number != 0U) && (count < sizeof(digits)));
    while ((count != 0U) && (line_length < sizeof(line)))
    {
        line[line_length++] = digits[--count];
    }
}

/**
 * @brief: 生成下一行诊断
 * @return {NULL}
 */
static void BuildReportLine(void)
{
    line_length = 0U;
    line_offset = 0U;
    /* 报告首行汇总系统与UART信息 */
    if (report_index == 0U)
    {
        SysMonitor_Snapshot snapshot;
        BspUart_Stats uart = {0U, 0U, 0U};
        SysMonitor_GetSnapshot(&snapshot);
        (void)BspUart_GetStats(BSP_UART_1, &uart);
        AppendText("FW " FW_VERSION " ms=");
        AppendNumber(snapshot.uptime_ms);
        AppendText(" state="); AppendNumber(snapshot.state);
        AppendText(" faults="); AppendNumber(snapshot.active_faults);
        AppendText(" init="); AppendNumber(snapshot.init_errors);
        AppendText(" rx_lost="); AppendNumber(uart.rx_overflows);
        AppendText(" rx_err="); AppendNumber(uart.rx_errors);
        AppendText(" tx_reject="); AppendNumber(uart.tx_rejected_bytes);
        AppendText(" reports_lost="); AppendNumber(dropped_reports);
        AppendText(" cmd_reject="); AppendNumber(rejected_commands);
    }
    else
    {
        Scheduler_Task task;
        Scheduler_Stats stats;
        uint64_t average;
        /* 先按排序下标取得任务编号，再按编号查询统计 */
        if (Scheduler_GetTask(report_index - 1U, &task) &&
            SysMonitor_GetTaskStats(task.id, &stats, &average))
        {
            AppendText("task="); AppendNumber(task.id);
            AppendText(" runs="); AppendNumber(stats.run_count);
            AppendText(" avg_us="); AppendNumber(average);
            AppendText(" max_us="); AppendNumber(stats.max_time_us);
            AppendText(" missed="); AppendNumber(stats.missed_periods);
            AppendText(" max_delay_ms="); AppendNumber(stats.max_delay_ms);
        }
    }
    AppendText("\r\n");
    ++report_index;
}

/**
 * @brief: 串口服务初始化
 * @param {ConsoleService_CommandSink} sink 命令回调，NULL时不转发
 * @return {NULL}
 */
void ConsoleService_Init(ConsoleService_CommandSink sink)
{
    command_sink = sink;
    line_length = 0U;
    line_offset = 0U;
    reporting = false;
    report_index = 0U;
    dropped_reports = 0U;
    rejected_commands = 0U;
}

/**
 * @brief: 请求一轮诊断报告
 * @return {NULL}
 * @note: 忙时丢弃新请求并计数
 */
void ConsoleService_RequestReport(void)
{
    /* 旧报告未完成时丢弃新请求 */
    if (reporting || (line_offset < line_length))
    {
        ++dropped_reports;
        return;
    }
    reporting = true;
    report_index = 0U;
}

/**
 * @brief: 有界处理命令与诊断输出
 * @return {NULL}
 * @note: 部分写入保留偏移，后续继续
 */
void ConsoleService_Update(void)
{
    uint8_t bytes[APP_CONSOLE_INPUT_BUDGET];
    size_t received = BspUart_Read(BSP_UART_1, bytes, sizeof(bytes));
    size_t i;
    for (i = 0U; i < received; ++i)
    {
        /* 查询字符由服务直接处理，无需进入产品状态命令队列 */
        if ((bytes[i] == '?') || (bytes[i] == 'i'))
        {
            ConsoleService_RequestReport();
        }
        /* 终端换行不算命令 */
        else if ((bytes[i] != '\r') && (bytes[i] != '\n') && (command_sink != NULL))
        {
            /* 回调只表示命令是否接受 */
            if (!command_sink((char)bytes[i])) { ++rejected_commands; }
        }
    }
    /* 上一行全部被UART接受后才生成下一行，不能提前覆盖line缓冲 */
    if (reporting && (line_offset >= line_length))
    {
        BuildReportLine();
        /* 停止生成新行，末行继续发送 */
        if (report_index > Scheduler_Count()) { reporting = false; }
    }
    /* 仅发送剩余片段，拥塞时保留偏移 */
    if (line_offset < line_length)
    {
        size_t count = line_length - line_offset;
        /* 限制每轮输出量，使诊断任务不会因报告很长而占用整个主循环 */
        if (count > APP_CONSOLE_OUTPUT_BUDGET) { count = APP_CONSOLE_OUTPUT_BUDGET; }
        line_offset += BspUart_Write(BSP_UART_1, (const uint8_t *)&line[line_offset], count);
    }
}

/**
 * @brief: 读取报告丢弃次数
 * @return {uint32_t} 报告丢弃次数
 */
uint32_t ConsoleService_GetDroppedReports(void)
{
    return dropped_reports;
}
