/**************************************************************************
 * @Function name  : fake_board.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : PC板级硬件替身
 **************************************************************************/
#include "fake_board.h"
#include "system_clock.h"
#include "bsp.h"
#include "bsp_led.h"
#include "bsp_key.h"
#include "bsp_uart.h"
#include <string.h>

/* 测试进程设置此开关，模拟时钟初始化成功或失败，不探测真实RCC */
bool fake_clock_success = true;
/* 测试进程设置此开关，模拟板级初始化失败路径 */
bool fake_bsp_success = true;
/* 置true时写回调返回0，用来验证服务面对拥塞会及时返回并保留发送偏移 */
bool fake_uart_blocked;
/* 观测一次服务写请求的最大长度，测试用它检查输出预算是否受控 */
size_t fake_uart_largest_write;
/* LED模拟逻辑状态，供集成测试断言，没有GPIO副作用 */
bool fake_led_on;
/* 收集PC模拟发送文本，末尾保留NUL，便于测试检查诊断字段 */
char fake_uart_output[8192];
/* 模拟输出已接受字节数，不超过输出数组容量减1 */
static size_t output_count;
/* 测试注入的下一批串口输入，不需要等待真实UART */
static char input[128];
/* 本批模拟输入有效字节数 */
static size_t input_count;
/* 本批模拟输入已经被服务取走的字节数 */
static size_t input_offset;
/* 单次按键模拟事件，被KEY0读取后清除 */
static bool key_pressed;

/**
 * @brief: 注入模拟串口输入
 * @param {const char *} text 以NUL结束的有效文本
 * @return {NULL}
 * @note: 超出128字节截断
 */
void FakeBoard_Receive(const char *text)
{
    input_count = strlen(text);
    if (input_count > sizeof(input)) { input_count = sizeof(input); }
    memcpy(input, text, input_count);
    input_offset = 0U;
}
/**
 * @brief: 注入一次按键事件
 * @return {NULL}
 */
void FakeBoard_PressKey(void) { key_pressed = true; }
/**
 * @brief: PC替身：返回测试预设的时钟初始化结果
 * @return {bool} fake_clock_success的当前值
 * @note: 仅PC测试，不访问硬件
 */
bool SystemClock_Init(void) { return fake_clock_success; }
/**
 * @brief: PC替身：返回测试时钟频率，不访问RCC
 * @return {uint32_t} 模拟成功时72MHz，失败时8MHz
 * @note: 仅PC测试，不访问硬件
 */
uint32_t SystemClock_GetHz(void) { return fake_clock_success ? 72000000U : 8000000U; }
/**
 * @brief: PC替身：返回测试预设的BSP初始化结果
 * @param {uint32_t} now_ms 时间(ms)，替身忽略
 * @return {bool} fake_bsp_success的当前值；now_ms忽略
 * @note: 仅PC测试，不访问硬件
 */
bool Bsp_Init(uint32_t now_ms) { (void)now_ms; return fake_bsp_success; }
/**
 * @brief: PC替身：把逻辑LED状态保存到PC变量
 * @param {BspLed_Id} id 逻辑编号，替身忽略
 * @param {bool} on 模拟LED状态
 * @return {bool} 固定true；忽略id，不操作GPIO
 * @note: 仅PC测试，不访问硬件
 */
bool BspLed_SetState(BspLed_Id id, bool on) { (void)id; fake_led_on = on; return true; }
/**
 * @brief: PC替身：翻转PC模拟LED状态
 * @param {BspLed_Id} id 逻辑编号，替身忽略
 * @return {bool} 固定true；忽略id
 * @note: 仅PC测试，不访问硬件
 */
bool BspLed_Toggle(BspLed_Id id) { (void)id; fake_led_on = !fake_led_on; return true; }
/**
 * @brief: PC替身：保留按键扫描调用位置，替身无需消抖
 * @param {uint32_t} now_ms 时间(ms)，替身忽略
 * @return {NULL} 占位字段；忽略now_ms
 * @note: 仅PC测试，不访问硬件
 */
void BspKey_Update(uint32_t now_ms) { (void)now_ms; }
/**
 * @brief: PC替身：仅为KEY0返回并消费测试注入的事件
 * @param {BspKey_Id} id 仅BSP_KEY_0可消费事件
 * @return {bool} true：KEY0有事件；false：无事件或其他按键
 * @note: 仅PC测试，不访问硬件
 */
bool BspKey_TakePressed(BspKey_Id id)
{
    bool pressed = (id == BSP_KEY_0) && key_pressed;
    if (pressed) { key_pressed = false; }
    return pressed;
}
/**
 * @brief: PC替身：从测试注入的输入串复制剩余字节
 * @param {BspUart_Id} id 逻辑编号，替身忽略
 * @param {uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} capacity 缓冲容量(byte)
 * @return {size_t} 实际复制字节数，不超过capacity；忽略id
 * @note: 仅PC测试，不访问硬件
 */
size_t BspUart_Read(BspUart_Id id, uint8_t *data, size_t capacity)
{
    size_t count = input_count - input_offset;
    (void)id;
    if (count > capacity) { count = capacity; }
    memcpy(data, input + input_offset, count);
    input_offset += count;
    return count;
}
/**
 * @brief: PC替身：模拟输出拥塞和部分写入，将文本收集到测试数组
 * @param {BspUart_Id} id 逻辑编号，替身忽略
 * @param {const uint8_t *} data 数据缓冲，非零长度时非NULL
 * @param {size_t} length 请求字节数
 * @return {size_t} 阻塞开关置位时0，否则每次最多接受8字节；忽略id
 * @note: 仅PC测试，不访问硬件
 */
size_t BspUart_Write(BspUart_Id id, const uint8_t *data, size_t length)
{
    size_t count = length;
    (void)id;
    if (length > fake_uart_largest_write) { fake_uart_largest_write = length; }
    if (fake_uart_blocked) { return 0U; }
    /* 强制部分写入，验证 Console 保留尚未发送的内容。 */
    /* 故意只接受最多8字节，强制服务经过多次部分写入，检查是否保存剩余文本 */
    if (count > 8U) { count = 8U; }
    /* 始终为字符串终止符保留1字节，测试输出数组不能越界 */
    if (count > sizeof(fake_uart_output) - output_count - 1U)
    {
        count = sizeof(fake_uart_output) - output_count - 1U;
    }
    memcpy(fake_uart_output + output_count, data, count);
    output_count += count;
    fake_uart_output[output_count] = '\0';
    return count;
}
/**
 * @brief: PC替身：把测试串口错误统计清为0
 * @param {BspUart_Id} id 逻辑编号，替身忽略
 * @param {BspUart_Stats *} stats 统计输出指针
 * @return {bool} 固定true；测试调用方保证stats有效，忽略id
 * @note: 仅PC测试，不访问硬件
 */
bool BspUart_GetStats(BspUart_Id id, BspUart_Stats *stats)
{
    (void)id;
    memset(stats, 0, sizeof(*stats));
    return true;
}
