/**************************************************************************
 * @Function name  : bsp_key.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 按键采样与事件读取
 **************************************************************************/
#include "bsp_key.h"
#include "bsp_key_filter.h"
#include "board_config.h"

/* 按键接线，NULL端口表示未配置 */
typedef struct
{
    GPIO_TypeDef *port;  /* GPIO端口，未配置为NULL */
    uint16_t pin;        /* 引脚位 */
    BitAction active;    /* 按下有效电平 */
} KeyConfig;
/* 保留统一有效按键下标 */
/* 保留统一有效按键下标 */
/* 保留统一逻辑编号 */
static const KeyConfig keys[BSP_KEY_COUNT] = {
#if FW_BOARD_ATK
    {BOARD_KEY_UP_PORT, BOARD_KEY_UP_PIN, BOARD_KEY_UP_ACTIVE},
    {BOARD_KEY0_PORT, BOARD_KEY0_PIN, BOARD_KEY0_ACTIVE},
    {BOARD_KEY1_PORT, BOARD_KEY1_PIN, BOARD_KEY1_ACTIVE}
#else
    {NULL, 0U, Bit_RESET},
    {BOARD_KEY0_PORT, BOARD_KEY0_PIN, BOARD_KEY0_ACTIVE},
    {NULL, 0U, Bit_RESET}
#endif
};
/* 每个逻辑按键独享消抖状态，主循环单写，不共用抖动计时 */
static BspKeyFilter filters[BSP_KEY_COUNT];
/* 初始化完成后才允许扫描和消费事件 */
static bool initialized;

/**
 * @brief: 读取按键原始状态
 * @param {size_t} id 有效按键下标
 * @return {bool} true按下；false释放
 */
static bool ReadPressed(size_t id)
{
    return GPIO_ReadInputDataBit(keys[id].port, keys[id].pin) == keys[id].active;
}

/**
 * @brief: 按键引脚配置
 * @return {NULL}
 */
static void Key_GPIO_Init(void)
{
    size_t i;
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BOARD_KEY_GPIO_CLOCKS, ENABLE);
    GPIO_StructInit(&GPIO_InitStructure);
    for (i = 0U; i < BSP_KEY_COUNT; ++i)
    {
        /* 通用板未配置的按键不能调用GPIO_Init，跳过后保留有效按键下标兼容性。 */
        /* 未接入按键不能配置或读取GPIO，也不参与过滤器初始化 */
        if (keys[i].port == NULL) { continue; }
        GPIO_InitStructure.GPIO_Pin = keys[i].pin;
        GPIO_InitStructure.GPIO_Mode = keys[i].active ? GPIO_Mode_IPD : GPIO_Mode_IPU;
        GPIO_Init(keys[i].port, &GPIO_InitStructure);
    }
}

/**
 * @brief: 按键消抖初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 * @note: GPIO配置完成后调用
 */
static void Key_Filter_Init(uint32_t now_ms)
{
    size_t i;

    for (i = 0U; i < BSP_KEY_COUNT; ++i)
    {
        /* 缺失按键没有可读取的GPIO，也不建立有效过滤器状态。 */
        /* 未接入按键不能配置或读取GPIO，也不参与过滤器初始化 */
        if (keys[i].port == NULL) { continue; }
        BspKeyFilter_Init(&filters[i], ReadPressed(i), now_ms);
    }
}

/**
 * @brief: 按键初始化
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {bool} true配置流程完成
 * @note: 上电按住不生成事件
 */
bool BspKey_Init(uint32_t now_ms)
{
    Key_GPIO_Init();                            /* 按键引脚 */
    Key_Filter_Init(now_ms);                    /* 消抖状态 */
    initialized = true;
    return true;
}

/**
 * @brief: 采样按键并推进消抖
 * @param {uint32_t} now_ms 当前时间(ms)
 * @return {NULL}
 */
void BspKey_Update(uint32_t now_ms)
{
    size_t i;
    /* 初始化之前没有有效引脚/稳定状态，直接返回，避免采样未准备好的硬件 */
    if (!initialized) { return; }
    for (i = 0U; i < BSP_KEY_COUNT; ++i)
    {
        /* 只扫描当前板真实配置的按键，NULL只是缺失资源占位 */
        if (keys[i].port != NULL)
        {
            BspKeyFilter_Update(&filters[i], ReadPressed(i), now_ms);
        }
    }
}

/**
 * @brief: 读取并清除按下事件
 * @param {BspKey_Id} id 逻辑编号
 * @return {bool} true有事件；false无事件或按键不可用
 * @note: 事件只消费一次，长按不重复
 */
bool BspKey_TakePressed(BspKey_Id id)
{
    /* 依次检查初始化、下标和端口后才消费过滤器事件，短路求值防止越界及缺失按键产生事件 */
    return initialized && ((unsigned)id < BSP_KEY_COUNT) &&
           (keys[id].port != NULL) &&
           BspKeyFilter_TakePressed(&filters[id]);
}
