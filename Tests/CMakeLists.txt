set(FW_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(TEST_INCLUDES
    Support
    "${FW_ROOT}/Components/Common"
    "${FW_ROOT}/Components/RingBuffer"
    "${FW_ROOT}/Components/CRC"
    "${FW_ROOT}/Config" "${FW_ROOT}/System"
    "${FW_ROOT}/Platform/STM32F103"
    "${FW_ROOT}/Platform/Compiler"
    "${FW_ROOT}/BSP" "${FW_ROOT}/BSP/Board" "${FW_ROOT}/BSP/Board/LED" "${FW_ROOT}/BSP/Board/KEY" "${FW_ROOT}/BSP/Peripheral/UART"
    "${FW_ROOT}/App"
    "${FW_ROOT}/Services/Console" "${FW_ROOT}/Services/Indicators")

function(fw_test name)
    add_executable(${name} ${ARGN})
    target_include_directories(${name} PRIVATE ${TEST_INCLUDES})
    target_compile_options(${name} PRIVATE -Wall -Wextra -Werror -pedantic)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

fw_test(test_ring_buffer Unit/test_ring_buffer.c "${FW_ROOT}/Components/RingBuffer/ring_buffer.c")
fw_test(test_crc16_modbus Unit/test_crc16_modbus.c "${FW_ROOT}/Components/CRC/crc16_modbus.c")
fw_test(test_sys_time Unit/test_sys_time.c Support/fake_time_port.c "${FW_ROOT}/System/sys_time.c")
foreach(clock_hz IN ITEMS 8000000 24000000 36000000 48000000)
    fw_test(test_sys_time_${clock_hz} Unit/test_sys_time.c Support/fake_time_port.c "${FW_ROOT}/System/sys_time.c")
    target_compile_definitions(test_sys_time_${clock_hz} PRIVATE TEST_CLOCK_HZ=${clock_hz}U)
endforeach()
fw_test(test_scheduler Unit/test_scheduler.c Support/fake_time.c "${FW_ROOT}/System/scheduler.c")
fw_test(test_scheduler_small Unit/test_scheduler.c Support/fake_time.c "${FW_ROOT}/System/scheduler.c")
target_compile_definitions(test_scheduler_small PRIVATE FW_SMALL_MEMORY=1 FW_UART_INSTANCES=1 FW_BOARD_ATK=0)
fw_test(test_sys_state Unit/test_sys_state.c "${FW_ROOT}/System/sys_state.c")
fw_test(test_bsp_key Unit/test_bsp_key.c "${FW_ROOT}/BSP/Board/KEY/bsp_key_filter.c")
fw_test(test_app_flow Integration/test_app_flow.c Support/fake_time.c Support/fake_board.c
    "${FW_ROOT}/App/app.c" "${FW_ROOT}/App/app_tasks.c"
    "${FW_ROOT}/App/app_control.c" "${FW_ROOT}/App/app_demo.c"
    "${FW_ROOT}/Services/Console/console_service.c"
    "${FW_ROOT}/Services/Indicators/indicator_service.c"
    "${FW_ROOT}/System/scheduler.c" "${FW_ROOT}/System/sys_state.c"
    "${FW_ROOT}/System/sys_monitor.c")
target_sources(test_app_flow PRIVATE "${FW_ROOT}/Components/RingBuffer/ring_buffer.c")
target_sources(test_app_flow PRIVATE "${FW_ROOT}/Platform/Compiler/stdio_port.c")
add_test(NAME test_init_clock_failure COMMAND test_app_flow clock)
add_test(NAME test_init_time_failure COMMAND test_app_flow time)
add_test(NAME test_init_bsp_failure COMMAND test_app_flow bsp)
add_test(NAME test_init_multiple_failures COMMAND test_app_flow all)
