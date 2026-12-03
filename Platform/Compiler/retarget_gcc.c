/**************************************************************************
 * @Function name  : retarget_gcc.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : GCC标准流适配与堆分配拒绝
 **************************************************************************/
#include "stdio_port.h"
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

/**
 * @brief: 拒绝文件关闭请求
 * @param {int} file 标准流描述符
 * @return {int} -1，errno=EBADF
 */
int _close(int file) { (void)file; errno = EBADF; return -1; }
/**
 * @brief: 拒绝字符流定位
 * @param {int} file 标准流描述符
 * @param {int} offset 偏移量，未使用
 * @param {int} origin 定位基准，未使用
 * @return {int} -1，errno=ESPIPE
 */
int _lseek(int file, int offset, int origin)
{
    (void)file; (void)offset; (void)origin; errno = ESPIPE; return -1;
}
/**
 * @brief: 判断是否为标准流
 * @param {int} file 标准流描述符
 * @return {int} 描述符0至2返回非零，其余0
 */
int _isatty(int file) { return (file >= 0) && (file <= 2); }
/**
 * @brief: 填写标准流设备类型
 * @param {int} file 标准流描述符
 * @param {struct stat *} status 设备状态输出，非NULL
 * @return {int} 0成功；无效参数返回-1/EBADF
 */
int _fstat(int file, struct stat *status)
{
    /* 这里只支持三个标准字符流，不能写入空stat对象或伪装普通文件描述符有效 */
    if ((status == NULL) || !_isatty(file)) { errno = EBADF; return -1; }
    status->st_mode = S_IFCHR;
    return 0;
}
/**
 * @brief: 读取标准输入
 * @param {int} file 标准流描述符
 * @param {char *} data 数据缓冲，非零长度时非NULL
 * @param {int} length 请求字节数
 * @return {int} 实际长度；无数据为-1/EAGAIN，参数错为-1/EBADF
 * @note: 无数据时立即返回EAGAIN
 */
int _read(int file, char *data, int length)
{
    size_t count;
    /* 只允许标准输入且长度非负，先检查再转换为无符号size_t，避免负长度变为巨大请求 */
    if ((file != 0) || (length < 0)) { errno = EBADF; return -1; }
    count = StdioPort_Read((uint8_t *)data, (size_t)length);
    /* 暂时无输入不等于等到输入才返回 */
    if ((count == 0U) && (length != 0)) { errno = EAGAIN; return -1; }
    return (int)count;
}

/**
 * @brief: 写入标准输出或错误流
 * @param {int} file 标准流描述符
 * @param {char *} data 数据缓冲，非零长度时非NULL
 * @param {int} length 请求字节数
 * @return {int} 实际长度；拥塞为-1/EAGAIN，参数错为-1/EBADF
 * @note: 支持部分写入，不阻塞重试
 */
int _write(int file, char *data, int length)
{
    size_t written;
    /* 只允许stdout/stderr且长度非负 */
    if (((file != 1) && (file != 2)) || (length < 0))
    {
        errno = EBADF;
        return -1;
    }
    written = StdioPort_Write((const uint8_t *)data, (size_t)length);
    /* 非零请求没有任何字节被接受时报告EAGAIN */
    if ((written == 0U) && (length != 0))
    {
        errno = EAGAIN;
        return -1;
    }
    return (int)written;
}

/* 明确拒绝堆分配。推荐 Console 接口，不依赖 libc 的缓冲分配行为。 */
/**
 * @brief: 拒绝堆扩展
 * @param {ptrdiff_t} increment 请求堆增长字节数，拒绝执行
 * @return {void *} (void *)-1，errno=ENOMEM
 * @note: 固定拒绝动态分配
 */
void *_sbrk(ptrdiff_t increment)
{
    (void)increment;
    errno = ENOMEM;
    return (void *)-1;
}
