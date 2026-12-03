/**************************************************************************
 * @Function name  : test_ring_buffer.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 环形队列边界与回绕测试
 **************************************************************************/
#include "ring_buffer.h"
#include "test_check.h"

/**
 * @brief: 执行环形队列边界与回绕测试的断言用例
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(void)
{
    RingBuffer buffer = {0};
    uint8_t storage[3];
    uint8_t value;
    unsigned i;
    CHECK(!RingBuffer_Init(NULL, storage, 3U));
    CHECK(!RingBuffer_Init(&buffer, NULL, 3U));
    CHECK(!RingBuffer_Init(&buffer, storage, 0U));
    CHECK(!RingBuffer_Push(&buffer, 1U));
    CHECK(RingBuffer_Init(&buffer, storage, sizeof(storage)));
    CHECK(!RingBuffer_Pop(&buffer, &value));
    for (i = 0U; i < 10000U; ++i)
    {
        CHECK(RingBuffer_Push(&buffer, (uint8_t)i));
        CHECK(RingBuffer_Push(&buffer, (uint8_t)(i + 1U)));
        CHECK(RingBuffer_Push(&buffer, (uint8_t)(i + 2U)));
        CHECK(!RingBuffer_Push(&buffer, 0U));
        CHECK(RingBuffer_Count(&buffer) == 3U);
        CHECK(!RingBuffer_Pop(&buffer, NULL));
        CHECK(RingBuffer_Pop(&buffer, &value) && value == (uint8_t)i);
        CHECK(RingBuffer_Pop(&buffer, &value) && value == (uint8_t)(i + 1U));
        CHECK(RingBuffer_Pop(&buffer, &value) && value == (uint8_t)(i + 2U));
        CHECK(RingBuffer_Count(&buffer) == 0U);
    }
    PASS();
}
