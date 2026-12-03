/**************************************************************************
 * @Function name  : app_config.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 应用周期、LED间隔和处理预算
 **************************************************************************/
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* 按键扫描调度周期(ms) */
#define APP_KEY_PERIOD_MS                 10U
/* 串口服务调度周期(ms) */
#define APP_UART_PERIOD_MS                10U
/* 检查LED闪烁条件的周期(ms) */
#define APP_LED_PERIOD_MS                 10U
/* 消费应用命令的周期(ms)，影响按键/串口请求到状态转换的响应时间 */
#define APP_CONTROL_PERIOD_MS             100U
/* 自动发起诊断报告的周期(ms) */
#define APP_MONITOR_PERIOD_MS             1000U
/* 正常状态LED每次翻转间隔(ms) */
#define APP_LED_NORMAL_INTERVAL_MS        500U
/* 故障状态LED每次翻转间隔(ms) */
#define APP_LED_FAULT_INTERVAL_MS         100U
/* 一次串口服务调用最多读取的请求字节数，限制解析占用 */
/* 一次串口服务调用最多读取的输入字节数，限制解析占用 */
#define APP_CONSOLE_INPUT_BUDGET          16U
/* 一次串口服务调用最多尝试发送的报告字节数，避免诊断长期占用任务 */
#define APP_CONSOLE_OUTPUT_BUDGET         48U
/* 有界计算负载默认关闭；仅用于受控实验，不驱动任何执行器。 */
/* 计算负载演示编译开关：0关闭、1允许显式请求 */
#define APP_DEMO_ENABLE                   0
/* 单次演示的最大计算迭代次数，不是毫秒数，耗时随主频及优化等级变化 */
#define APP_DEMO_LOAD_ITERATIONS          500000UL

#endif /* APP_CONFIG_H */
