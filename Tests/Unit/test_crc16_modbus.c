/**************************************************************************
 * @Function name  : test_crc16_modbus.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : CRC标准向量与参数测试
 **************************************************************************/
#include "crc16_modbus.h"
#include "test_check.h"
/**
 * @brief: 执行CRC标准向量与参数测试的断言用例
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(void)
{
    uint16_t crc = 0U;
    const uint8_t query[] = {1U, 3U, 0U, 0U, 0U, 10U};
    CHECK(Crc16Modbus_Calculate((const uint8_t *)"123456789", 9U, &crc));
    CHECK(crc == 0x4B37U);
    CHECK(Crc16Modbus_Calculate(query, sizeof(query), &crc));
    CHECK(crc == 0xCDC5U);
    CHECK(Crc16Modbus_Calculate(NULL, 0U, &crc) && crc == 0xFFFFU);
    CHECK(!Crc16Modbus_Calculate(NULL, 1U, &crc));
    CHECK(!Crc16Modbus_Calculate(query, sizeof(query), NULL));
    PASS();
}
