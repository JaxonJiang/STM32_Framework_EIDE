/**************************************************************************
 * @Function name  : test_check.h
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : PC测试断言与计数
 **************************************************************************/
#ifndef TEST_CHECK_H
#define TEST_CHECK_H
#include <stdio.h>
#include <stdlib.h>

/* 当前测试翻译单元执行的CHECK数量，成功时由PASS打印 */
static unsigned checks;
/* 测试断言始终执行，NDEBUG不会移除 */
#define CHECK(expression) do { ++checks; if (!(expression)) { \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expression); exit(1); \
} } while (0)
/* 当前测试全部检查通过后输出计数并返回0 */
#define PASS() do { printf("PASS: %u checks\n", checks); return 0; } while (0)
#endif
