/**************************************************************************
 * @Function name  : board_config.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 板级引脚、有效电平及示例接线
 **************************************************************************/
#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H
#include "stm32f10x.h"
#include "mcu_config.h"

/* ATK 示例，未经原理图/实物确认。换板须检查有效电平、晶振和冲突。 */
/* 0表示接线未通过原理图/实物确认 */
#define BOARD_CONFIG_CONFIRMED       0
/* 板级示例外部晶振频率(Hz) */
#define BOARD_HSE_HZ                 8000000U
/* 默认USART1调试波特率，单位bit/s，当前收发格式为8N1 */
#define BOARD_UART_BAUD_RATE         115200U
#if FW_BOARD_ATK
/* 当前板型实际配置的LED数量，决定驱动私有数组及有效编号范围 */
#define BOARD_LED_COUNT              2U
/* 当前LED端口所需APB2时钟位组合，初始化时统一使能 */
#define BOARD_LED_GPIO_CLOCKS        (RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOE)
/* 当前按键端口所需APB2时钟位组合，初始化时统一使能 */
#define BOARD_KEY_GPIO_CLOCKS        (RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOE)
/* LED0：GPIO端口 */
#define BOARD_LED0_PORT              GPIOB
/* LED0：引脚位 */
#define BOARD_LED0_PIN               GPIO_Pin_5
/* LED0：GPIO时钟位 */
#define BOARD_LED0_CLOCK             RCC_APB2Periph_GPIOB
/* LED1：GPIO端口 */
#define BOARD_LED1_PORT              GPIOE
/* LED1：引脚位 */
#define BOARD_LED1_PIN               GPIO_Pin_5
/* LED1：GPIO时钟位 */
#define BOARD_LED1_CLOCK             RCC_APB2Periph_GPIOE
/* 点亮LED所需的物理输出电平 */
#define BOARD_LED_ACTIVE_LEVEL       Bit_RESET
/* KEY_UP：GPIO端口 */
#define BOARD_KEY_UP_PORT            GPIOA
/* KEY_UP：引脚位 */
#define BOARD_KEY_UP_PIN             GPIO_Pin_0
/* KEY_UP：GPIO时钟位 */
#define BOARD_KEY_UP_CLOCK           RCC_APB2Periph_GPIOA
/* KEY_UP：按下有效电平 */
#define BOARD_KEY_UP_ACTIVE          Bit_SET
/* KEY0：GPIO端口 */
#define BOARD_KEY0_PORT              GPIOE
/* KEY0：引脚位 */
#define BOARD_KEY0_PIN               GPIO_Pin_4
/* KEY0：GPIO时钟位 */
#define BOARD_KEY0_CLOCK             RCC_APB2Periph_GPIOE
/* KEY0：按下有效电平 */
#define BOARD_KEY0_ACTIVE            Bit_RESET
/* KEY1：GPIO端口 */
#define BOARD_KEY1_PORT              GPIOE
/* KEY1：引脚位 */
#define BOARD_KEY1_PIN               GPIO_Pin_3
/* KEY1：GPIO时钟位 */
#define BOARD_KEY1_CLOCK             RCC_APB2Periph_GPIOE
/* KEY1：按下有效电平 */
#define BOARD_KEY1_ACTIVE            Bit_RESET
#else
/* 通用接线示例：PC13 LED、PA0 KEY0。不假定这些器件实际焊接在板上。 */
/* 当前板型实际配置的LED数量，决定驱动私有数组及有效编号范围 */
#define BOARD_LED_COUNT              1U
/* 当前LED端口所需APB2时钟位组合，初始化时统一使能 */
#define BOARD_LED_GPIO_CLOCKS        RCC_APB2Periph_GPIOC
/* 当前按键端口所需APB2时钟位组合，初始化时统一使能 */
#define BOARD_KEY_GPIO_CLOCKS        RCC_APB2Periph_GPIOA
/* LED0：GPIO端口 */
#define BOARD_LED0_PORT              GPIOC
/* LED0：引脚位 */
#define BOARD_LED0_PIN               GPIO_Pin_13
/* LED0：GPIO时钟位 */
#define BOARD_LED0_CLOCK             RCC_APB2Periph_GPIOC
/* 点亮LED所需的物理输出电平 */
#define BOARD_LED_ACTIVE_LEVEL       Bit_RESET
/* KEY0：GPIO端口 */
#define BOARD_KEY0_PORT              GPIOA
/* KEY0：引脚位 */
#define BOARD_KEY0_PIN               GPIO_Pin_0
/* KEY0：GPIO时钟位 */
#define BOARD_KEY0_CLOCK             RCC_APB2Periph_GPIOA
/* KEY0：按下有效电平 */
#define BOARD_KEY0_ACTIVE            Bit_SET
#endif

/* UART1：GPIO端口 */
#define BOARD_UART1_PORT             GPIOA
/* UART1：TX引脚 */
#define BOARD_UART1_TX_PIN           GPIO_Pin_9
/* UART1：RX引脚 */
#define BOARD_UART1_RX_PIN           GPIO_Pin_10
/* UART1：GPIO时钟位 */
#define BOARD_UART1_GPIO_CLOCK       RCC_APB2Periph_GPIOA
/* UART2：GPIO端口 */
#define BOARD_UART2_PORT             GPIOA
/* UART2：TX引脚 */
#define BOARD_UART2_TX_PIN           GPIO_Pin_2
/* UART2：RX引脚 */
#define BOARD_UART2_RX_PIN           GPIO_Pin_3
/* UART2：GPIO时钟位 */
#define BOARD_UART2_GPIO_CLOCK       RCC_APB2Periph_GPIOA
/* UART3：GPIO端口 */
#define BOARD_UART3_PORT             GPIOB
/* UART3：TX引脚 */
#define BOARD_UART3_TX_PIN           GPIO_Pin_10
/* UART3：RX引脚 */
#define BOARD_UART3_RX_PIN           GPIO_Pin_11
/* UART3：GPIO时钟位 */
#define BOARD_UART3_GPIO_CLOCK       RCC_APB2Periph_GPIOB
#endif /* BOARD_CONFIG_H */
