/**************************************************************************
 * @Function name  : app_config.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-10 15:23:00
 * @Description    : LED检查周期与翻转间隔
 **************************************************************************/
#ifndef APP_CONFIG_H
#define APP_CONFIG_H
/* LED任务检查周期，ms */
#define APP_LED_PERIOD_MS 10U
/* LED翻转间隔，ms；完整亮灭一轮约为两倍 */
#define APP_LED_NORMAL_INTERVAL_MS 50U
#endif
