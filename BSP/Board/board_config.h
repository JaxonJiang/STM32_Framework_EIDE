/**************************************************************************
 * @Function name  : board_config.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-11 15:20:39
 * @Description    : 单颗LED接线与有效电平
 **************************************************************************/
#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H
#include "stm32f10x.h"
#include "mcu_config.h"
// clang-format off
#define BOARD_CONFIG_CONFIRMED        0           // 尚未通过原理图/实物确认(仅提醒)
#define BOARD_HSE_HZ                  8000000U    // 外部高速时钟频率
/* ----------------------------------- LED ---------------------------------- */
#define BOARD_LED_COUNT               1U
#define BOARD_LED_GPIO_CLOCKS         RCC_APB2Periph_GPIOB
#define BOARD_LED_ACTIVE_LEVEL        Bit_RESET
/* LED0 */
#define BOARD_LED0_PORT               GPIOB
#define BOARD_LED0_PIN                GPIO_Pin_5
#define BOARD_LED0_CLOCK              RCC_APB2Periph_GPIOB
#define BOARD_LED0_CLOCK              RCC_APB2Periph_GPIOB

#define BOARD_LED0_CLOCK              RCC_APB2Periph_GPIOB

#define BOARD_LED0_CLOCK              RCC_APB2Periph_GPIOB

/* ----------------------------------- END ---------------------------------- */
#endif /* BOARD_CONFIG_H */
