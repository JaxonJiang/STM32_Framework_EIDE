/**************************************************************************
 * @Function name  : bsp_led.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : LED GPIO控制
 **************************************************************************/
#include "bsp_led.h"
#include "board_config.h"

/* LED接线 */
typedef struct
{
    GPIO_TypeDef *port;  /* GPIO端口 */
    uint16_t pin;        /* 引脚位 */
} LedConfig;
/* 只读物理接线表 */
static const LedConfig leds[BOARD_LED_COUNT] = {
    {BOARD_LED0_PORT, BOARD_LED0_PIN},
#if BOARD_LED_COUNT > 1U
    {BOARD_LED1_PORT, BOARD_LED1_PIN}
#endif
};
/* 主循环中的初始化完成标志 */
static bool initialized;

/**
 * @brief: 检查编号及初始化状态
 * @param {BspLed_Id} id 逻辑编号
 * @return {bool} true有效；false不可用
 */
static bool IsValid(BspLed_Id id)
{
    /* 同时检查初始化与实际板级数量 */
    return initialized && ((unsigned)id < BOARD_LED_COUNT);
}

/**
 * @brief: LED引脚配置
 * @return {NULL}
 */
static void Led_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    size_t i;

    RCC_APB2PeriphClockCmd(BOARD_LED_GPIO_CLOCKS, ENABLE);
    GPIO_StructInit(&GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    for (i = 0U; i < BOARD_LED_COUNT; ++i)
    {
        /* 先预置熄灭电平，减少上电瞬态 */
        GPIO_WriteBit(leds[i].port, leds[i].pin,
                      (BitAction)!BOARD_LED_ACTIVE_LEVEL);
        GPIO_InitStructure.GPIO_Pin = leds[i].pin;
        GPIO_Init(leds[i].port, &GPIO_InitStructure);
    }
}

/**
 * @brief: LED初始化
 * @return {bool} true配置流程完成
 * @note: 先预置熄灭电平再切输出模式
 */
bool BspLed_Init(void)
{
    Led_GPIO_Init();                            /* LED引脚 */
    initialized = true;
    return true;
}

/**
 * @brief: 设置LED亮灭
 * @param {BspLed_Id} id 逻辑编号
 * @param {bool} on true亮，false灭
 * @return {bool} true成功；false未初始化或编号无效
 */
bool BspLed_SetState(BspLed_Id id, bool on)
{
    /* 拒绝未就绪或无效编号 */
    if (!IsValid(id)) { return false; }
    GPIO_WriteBit(leds[id].port, leds[id].pin,
                  on ? BOARD_LED_ACTIVE_LEVEL : (BitAction)!BOARD_LED_ACTIVE_LEVEL);
    return true;
}

/**
 * @brief: 读取LED逻辑状态
 * @param {BspLed_Id} id 逻辑编号
 * @param {bool *} on 亮灭状态输出指针
 * @return {bool} true成功；false编号或指针无效、未初始化
 * @note: 读取输出锁存值，不检测实际发光
 */
bool BspLed_GetState(BspLed_Id id, bool *on)
{
    /* 读取必须同时具备有效LED和接收状态指针，失败时不写输出参数 */
    if (!IsValid(id) || (on == NULL)) { return false; }
    *on = GPIO_ReadOutputDataBit(leds[id].port, leds[id].pin) == BOARD_LED_ACTIVE_LEVEL;
    return true;
}

/**
 * @brief: 翻转LED状态
 * @param {BspLed_Id} id 逻辑编号
 * @return {bool} true成功；falseLED不可用
 */
bool BspLed_Toggle(BspLed_Id id)
{
    bool on;
    return BspLed_GetState(id, &on) && BspLed_SetState(id, !on);
}
