/**************************************************************************
 * @Function name  : crc16_modbus.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : CRC16-Modbus计算接口
 **************************************************************************/
#ifndef CRC16_MODBUS_H
#define CRC16_MODBUS_H
#include "fw_types.h"

/* data 可以在 length=0 时为空；有效空消息的初值为 0xFFFF。 */
/**
 * @brief: 计算CRC16-Modbus
 * @param {const uint8_t *} data 输入字节；仅length=0允许NULL
 * @param {size_t} length 请求字节数
 * @param {uint16_t *} result CRC输出指针，非NULL
 * @return {bool} true成功；false指针与长度不符
 * @note: 空消息CRC为0xFFFF
 */
bool Crc16Modbus_Calculate(const uint8_t *data, size_t length, uint16_t *result);
#endif /* CRC16_MODBUS_H */
