/**************************************************************************
 * @Function name  : test_indicator.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-10
 * @Description    : 单LED翻转间隔与回绕测试
 **************************************************************************/
#include "indicator_service.h"
#include "bsp_led.h"
#include "test_check.h"
static unsigned toggles;
/**
 * @brief: 模拟LED翻转
 * @param {BspLed_Id} id LED编号
 * @return {bool} true成功
 */
bool BspLed_Toggle(BspLed_Id id) { CHECK(id == BSP_LED_0); ++toggles; return true; }
/**
 * @brief: 验证LED计时与回绕
 * @return {int} 0通过；失败退出1
 */
int main(void)
{
    IndicatorService_Init(1000U);
    IndicatorService_Update(1499U); CHECK(toggles == 0U);
    IndicatorService_Update(1500U); CHECK(toggles == 1U);
    IndicatorService_Update(1501U); CHECK(toggles == 1U);
    IndicatorService_Update(2000U); CHECK(toggles == 2U);
    IndicatorService_Init(UINT32_MAX - 99U);
    IndicatorService_Update(399U); CHECK(toggles == 2U);
    IndicatorService_Update(400U); CHECK(toggles == 3U);
    PASS();
}
