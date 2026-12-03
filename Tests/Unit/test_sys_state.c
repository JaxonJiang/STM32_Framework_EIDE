/**************************************************************************
 * @Function name  : test_sys_state.c
 * @Author         : Jaxon Jiang
 * @Date           : 2026-12-02
 * @LastEditors    : Jaxon Jiang
 * @LastEditTime   : 2026-12-02
 * @Description    : 状态转换与故障恢复测试
 **************************************************************************/
#include "sys_state.h"
#include "test_check.h"
/**
 * @brief: 执行状态转换与故障恢复测试的断言用例
 * @return {int} 0成功；断言失败退出1
 * @note: 独立PC测试，不进入固件
 */
int main(void)
{
    SysState_Init();
    CHECK(SysState_Get() == SYS_STATE_INIT);
    CHECK(!SysState_Start(true));
    CHECK(!SysState_CompleteInit(false));
    CHECK(!SysState_IsRunPermitted());
    CHECK(!SysState_AcknowledgeFault());
    SysState_Init();
    CHECK(SysState_CompleteInit(true));
    CHECK(!SysState_Start(false));
    CHECK(SysState_Start(true) && SysState_IsRunPermitted());
    CHECK(SysState_Stop());
    CHECK(!SysState_Start(true));
    CHECK(SysState_ResetStop());
    CHECK(SysState_Start(true));
    CHECK(!SysState_RaiseFault(0U));
    CHECK(SysState_RaiseFault(1U));
    CHECK(!SysState_IsRunPermitted());
    CHECK(!SysState_AcknowledgeFault());
    CHECK(SysState_ClearFault(1U));
    CHECK(SysState_Get() == SYS_STATE_FAULT);
    CHECK(!SysState_Start(true));
    CHECK(SysState_AcknowledgeFault());
    CHECK(SysState_Get() == SYS_STATE_IDLE && !SysState_IsRunPermitted());
    CHECK(SysState_Start(true));
    PASS();
}
