/**************************************************************************
 * @Function name  : sys_time_port.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : SysTick与DWT硬件适配
 **************************************************************************/
#include "sys_time_port.h"
#include "stm32f10x.h"

/**
 * @brief: 硬件时基初始化
 * @param {uint32_t} core_clock_hz 实际内核频率(Hz)，至少1MHz且为1MHz整数倍
 * @return {bool} true成功；false时基被占用或硬件配置失败
 * @note: 不覆盖已启用的SysTick
 */
bool SysTimePort_Init(uint32_t core_clock_hz)
{
    /* 不覆盖其他代码已启动的 SysTick。时基只允许本模块拥有。 */
    /* 拒绝覆盖已占用的SysTick */
    if ((SysTick->CTRL & SysTick_CTRL_ENABLE_Msk) != 0U)
    {
        return false;
    }
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    /* 确认计数使能确实可写 */
    if ((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) == 0U)
    {
        return false;
    }
    /* 将实际CPU频率换算为1ms重载周期，并检查CMSIS是否拒绝超出24位范围的重载值 */
    return SysTick_Config(core_clock_hz / 1000U) == 0U;
}

/**
 * @brief: 读取DWT计数
 * @return {uint32_t} 32位周期计数
 * @note: 受回绕与调试暂停影响
 */
uint32_t SysTimePort_GetCycles(void)
{
    return DWT->CYCCNT;
}
