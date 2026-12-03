/**************************************************************************
 * @Function name  : crc16_modbus.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : CRC16-Modbus计算
 **************************************************************************/
#include "crc16_modbus.h"

/**
 * @brief: 计算CRC16-Modbus
 * @param {const uint8_t *} data 输入字节；仅length=0允许NULL
 * @param {size_t} length 请求字节数
 * @param {uint16_t *} result CRC输出指针，非NULL
 * @return {bool} true成功；false指针与长度不符
 * @note: 空消息CRC为0xFFFF
 */
bool Crc16Modbus_Calculate(const uint8_t *data, size_t length, uint16_t *result)
{
    size_t i;
    uint8_t bit;
    /* Modbus CRC初值 */
    uint16_t crc = 0xFFFFU;
    /* 结果始终需要可写指针 */
    if ((result == NULL) || ((data == NULL) && (length != 0U)))
    {
        return false;
    }
    for (i = 0U; i < length; ++i)
    {
        crc ^= data[i];
        for (bit = 0U; bit < 8U; ++bit)
        {
            /* 低位为1时移位后异或反射多项式0xA001，否则只移位 */
            crc = (crc & 1U) ? (uint16_t)((crc >> 1U) ^ 0xA001U) :
                               (uint16_t)(crc >> 1U);
        }
    }
    *result = crc;
    return true;
}
