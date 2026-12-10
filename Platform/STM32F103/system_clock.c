/**************************************************************************
 * @Function name  : system_clock.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : F1时钟初始化与频率维护
 **************************************************************************/
#include "system_clock.h"
#include "stm32f10x.h"
#include "system_config.h"

/* 运行库初始化后缺省为8MHz HSI */
uint32_t SystemCoreClock = 8000000U;

/**
 * @brief: 读取实际内核频率
 * @return {uint32_t} 内核频率(Hz)
 */
uint32_t SystemClock_GetHz(void)
{
    return SystemCoreClock;
}

/* Reset_Handler 调用时尚未完成 C 数据段初始化，只操作硬件寄存器。 */
/**
 * @brief: 保留HSI并设置中断向量
 * @return {NULL}
 * @note: 运行库初始化前调用，仅操作寄存器
 */
void SystemInit(void)
{
    RCC->CR |= RCC_CR_HSION;
    RCC->CFGR = 0U;
    RCC->CR &= ~(RCC_CR_PLLON | RCC_CR_HSEON | RCC_CR_CSSON);
    RCC->CIR = 0U;
    SCB->VTOR = FLASH_BASE;
}

/**
 * @brief: 有界等待寄存器状态
 * @param {volatile uint32_t *} reg 有效寄存器地址
 * @param {uint32_t} mask 待检查位
 * @param {uint32_t} expected 目标位值
 * @return {bool} true已匹配；false超时
 * @note: 不依赖尚未启动的SysTick
 */
static bool WaitBits(volatile uint32_t *reg, uint32_t mask, uint32_t expected)
{
    /* 启动时尚不能依赖SysTick，用固定轮询次数提供等待上限，而非假定毫秒超时 */
    uint32_t remaining = SYSTEM_CLOCK_STARTUP_LIMIT;
    while (((*reg & mask) != expected) && (remaining != 0U))
    {
        --remaining;
    }
    return (*reg & mask) == expected;
}

/**
 * @brief: 更新内核频率变量
 * @return {NULL}
 * @note: 仅识别模板预设PLL/HSI配置
 */
void SystemCoreClockUpdate(void)
{
    /* 仅支持目标声明的8MHz HSE配置；运行时不允许任意改变PLL。 */
    SystemCoreClock = ((RCC->CFGR & RCC_CFGR_SWS) == RCC_CFGR_SWS_PLL) ?
                      FW_SYSCLK_HZ : 8000000U;
}

/**
 * @brief: 系统时钟初始化
 * @return {bool} true目标时钟就绪；false启动失败
 * @note: 8MHz HSE；等待上限为轮询次数
 */
bool SystemClock_Init(void)
{
    RCC->CR |= RCC_CR_HSION;
    /* 基础HSI未就绪就无法保证后续时钟操作，不继续盲目配置PLL */
    if (!WaitBits(&RCC->CR, RCC_CR_HSIRDY, RCC_CR_HSIRDY))
    {
        return false;
    }
    RCC->CR |= RCC_CR_HSEON;
    /* 外部晶振可能缺失或频率/电路不符 */
    if (!WaitBits(&RCC->CR, RCC_CR_HSERDY, RCC_CR_HSERDY))
    {
        SystemCoreClockUpdate();
        return false;
    }
#if defined(STM32F10X_LD_VL) || defined(STM32F10X_MD_VL) || defined(STM32F10X_HD_VL)
    /* Value-line Flash在24MHz下不使用普通F1的等待周期配置。 */
    FLASH->ACR = 0U;
#else
    FLASH->ACR = FLASH_ACR_PRFTBE |
                 ((FW_SYSCLK_HZ > 48000000U) ? FLASH_ACR_LATENCY_2 :
                  ((FW_SYSCLK_HZ > 24000000U) ? FLASH_ACR_LATENCY_1 : FLASH_ACR_LATENCY_0));
#endif
#if defined(STM32F10X_CL) || defined(STM32F10X_LD_VL) || \
    defined(STM32F10X_MD_VL) || defined(STM32F10X_HD_VL)
    RCC->CFGR2 = 0U; /* PREDIV1=/1，CL不使用PLL2。 */
#endif
/* 8MHz HSE：x3=24M，/2再x9=36M，x6=48M，x9=72M；48/72M时APB1除2 */
#if FW_SYSCLK_HZ == 24000000U
    RCC->CFGR = RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL3;
#elif FW_SYSCLK_HZ == 36000000U
    RCC->CFGR = RCC_CFGR_PLLSRC | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMULL9;
#elif FW_SYSCLK_HZ == 48000000U
    RCC->CFGR = RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL6;
#else
    RCC->CFGR = RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9;
#endif
    RCC->CR |= RCC_CR_PLLON;
    /* PLL未锁定时不能切换为系统时钟，保留当前时钟并报告初始化失败 */
    if (!WaitBits(&RCC->CR, RCC_CR_PLLRDY, RCC_CR_PLLRDY))
    {
        SystemCoreClockUpdate();
        return false;
    }
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;
    /* 等待实际切换完成，失败尝试退回HSI */
    if (!WaitBits(&RCC->CFGR, RCC_CFGR_SWS, RCC_CFGR_SWS_PLL))
    {
        RCC->CFGR &= ~RCC_CFGR_SW;
        (void)WaitBits(&RCC->CFGR, RCC_CFGR_SWS, RCC_CFGR_SWS_HSI);
        SystemCoreClockUpdate();
        return false;
    }
    SystemCoreClockUpdate();
    return true;
}
