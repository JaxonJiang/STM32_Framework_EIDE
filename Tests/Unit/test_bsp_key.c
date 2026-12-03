/**************************************************************************
 * @Function name  : test_bsp_key.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 按键消抖与事件测试
 **************************************************************************/
#include "bsp_key_filter.h"
#include "test_check.h"
/**
 * @brief: 执行按键消抖与事件测试的断言用例
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(void)
{
    BspKeyFilter filter;
    BspKeyFilter_Init(&filter, false, 0U);
    BspKeyFilter_Update(&filter, true, 10U);
    BspKeyFilter_Update(&filter, false, 15U);
    BspKeyFilter_Update(&filter, true, 20U);
    BspKeyFilter_Update(&filter, true, 49U);
    CHECK(!BspKeyFilter_TakePressed(&filter));
    BspKeyFilter_Update(&filter, true, 50U);
    CHECK(BspKeyFilter_TakePressed(&filter));
    CHECK(!BspKeyFilter_TakePressed(&filter));
    BspKeyFilter_Update(&filter, true, 500U);
    CHECK(!BspKeyFilter_TakePressed(&filter));
    BspKeyFilter_Update(&filter, false, UINT32_MAX - 10U);
    BspKeyFilter_Update(&filter, false, 19U);
    CHECK(!filter.stable);
    BspKeyFilter_Update(&filter, true, 20U);
    BspKeyFilter_Update(&filter, true, 50U);
    CHECK(BspKeyFilter_TakePressed(&filter));
    BspKeyFilter_Init(&filter, true, 0U);
    CHECK(!BspKeyFilter_TakePressed(&filter));
    PASS();
}
