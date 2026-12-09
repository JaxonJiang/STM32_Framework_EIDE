# 测试与验证

## PC 自动测试

PC测试不操作STM32寄存器，与固件分开构建，无需修改.c文件开关。使用CMake HostTests配置，构建后运行CTest。

| 测试 | 覆盖 |
|---|---|
| test_ring_buffer | 非法参数、满空、顺序、1万轮下标回绕 |
| test_crc16_modbus | 123456789→0x4B37、标准查询帧、空消息、空指针 |
| test_sys_time | 初始化失败、重试、幂等、时钟不匹配、超时回绕 |
| test_sys_time_频率 | 分别在8/24/36/48MHz下验证初始化、每微秒周期换算、重复初始化和回绕 |
| test_scheduler | 注册异常、容量、顺序、启停、毫秒回绕、DWT回绕、迟到跳过、同轮前任务耗时影响、回调内修改限制 |
| test_scheduler_small | 同一调度行为在小内存8任务容量下运行，验证容量边界与行为一致 |
| test_sys_state | 初始化失败锁定、正常启停、故障清除与人工确认、不自动运行 |
| test_bsp_key | 抖动、稳定窗口、长按单次事件、释放和时间回绕 |
| test_app_flow | 正常初始化、串口/按键到状态机、连续命令、故障禁止运行、部分写入与拥塞、指示灯策略 |
| 初始化失败四个进程 | 时钟/时基/BSP单独失败及三者同时失败，核对错误位累积、任务注册和故障锁定 |

测试使用CHECK宏而非受NDEBUG影响的assert。替身仅验证软件逻辑，不证明SPL配置或实物波形正确。

## 构建与静态配置

GCC Debug/Release检查编译、链接、Flash/RAM和产物；EIDE使用真实unify_builder及目标配置，不用CMake冒充EIDE构建；AC5工具不可用时标记未验证。

验证启动向量数量及顺序、初始栈、Reset_Handler、各目标的源文件/宏/链接路径、工具链切换输出隔离、四版公共源码与官方库哈希。

## 硬件验证计划

1. 核对board_config.h中的引脚、有效电平、HSE频率、电源和UART电平。
2. 按所选芯片测量24/36/48/72MHz时钟与1ms节拍、500ms/100ms翻转间隔。
3. 验证按键按下/释放、上电已按下行为及实际抖动。
4. UART三路逐一验证中断、满缓冲、线路错误、连续输入及输出拥塞。
5. 禁用HSE验证HSI回退及FAULT，禁止演示命令清除初始化失败。
6. 受控开启APP_DEMO_ENABLE，发送l并观察max_us、missed和max_delay变化；完成后关闭。
7. 检查调试暂停、长时间运行、SysTick/DWT回绕条件与实际任务预算。

当前不自动烧录、不声称已完成以上硬件步骤。没有实际设备协议的电机、蓝牙、PID闭环不在V1.0硬件验收范围。

## 多芯片回归

工具 tools/verify_f1_config.mjs 检查37种配置的时钟、Flash/RAM、8种启动向量及EIDE/Keil配置；tools/validate_f1_builds.mjs 对74个EIDE GCC目标逐一执行干净构建，解析ELF中初始SP，检查其等于所选SRAM顶端，并在切回3个旧目标后再构建。日志位于发行包顶层 build/multi_mcu。PC测试每版16项；AC5和硬件另行验证，不用配置检查替代。
