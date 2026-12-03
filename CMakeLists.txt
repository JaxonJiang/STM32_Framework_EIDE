cmake_minimum_required(VERSION 3.22)
option(FW_HOST_TESTS "Build PC tests instead of firmware" OFF)
project(stm32_framework C ASM)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(FW_HOST_TESTS)
 enable_testing()
 add_subdirectory(Tests)
 return()
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Project/KEIL_ONLY")
 message(FATAL_ERROR "Keil edition: use MDK for firmware; CMake supports PC tests only")
endif()
include(Project/GCC/mcu_select.cmake)
add_executable(stm32_framework
 "Core/main.c"
 "Core/stm32f10x_it.c"
 "BSP/Board/KEY/bsp_key.c"
 "BSP/Board/KEY/bsp_key_filter.c"
 "BSP/Board/LED/bsp_led.c"
 "BSP/bsp.c"
 "BSP/Peripheral/UART/bsp_uart.c"
 "Components/CRC/crc16_modbus.c"
 "Components/RingBuffer/ring_buffer.c"
 "System/scheduler.c"
 "System/sys_monitor.c"
 "System/sys_state.c"
 "System/sys_time.c"
 "Services/Console/console_service.c"
 "Services/Indicators/indicator_service.c"
 "App/app.c"
 "App/app_control.c"
 "App/app_demo.c"
 "App/app_tasks.c"
 "Platform/STM32F103/system_clock.c"
 "Platform/STM32F103/sys_time_port.c"
 "Platform/Compiler/stdio_port.c"
 "Platform/SPL/src/misc.c"
 "Platform/SPL/src/stm32f10x_gpio.c"
 "Platform/SPL/src/stm32f10x_rcc.c"
 "Platform/SPL/src/stm32f10x_usart.c"
 "Platform/SPL/src/stm32f10x_flash.c"
 "Platform/Compiler/retarget_gcc.c"
 "${FW_MCU_STARTUP}"
)
set_target_properties(stm32_framework PROPERTIES SUFFIX ".elf")
target_include_directories(stm32_framework PRIVATE "Core" "BSP" "BSP/Board" "BSP/Board/LED" "BSP/Board/KEY" "BSP/Peripheral/UART" "Components/Common" "Components/RingBuffer" "Components/CRC" "System" "Services/Indicators" "Services/Console" "App" "Config" "Platform/Compiler" "Platform/STM32F103" "Platform/CMSIS/Device" "Platform/CMSIS/Core/Include" "Platform/SPL/inc")
target_compile_definitions(stm32_framework PRIVATE ${FW_MCU_DEFINES})
target_compile_options(stm32_framework PRIVATE -Wall -Wextra -ffunction-sections -fdata-sections
 "$<$<CONFIG:Debug>:-Og>" "$<$<CONFIG:Debug>:-g3>" "$<$<CONFIG:Release>:-Os>")
target_link_options(stm32_framework PRIVATE "-T${CMAKE_CURRENT_SOURCE_DIR}/${FW_MCU_LINKER}"
 --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections -Wl,-z,noexecstack
 "-Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/stm32_framework.map" -Wl,--print-memory-usage)
add_custom_command(TARGET stm32_framework POST_BUILD
 COMMAND "${CMAKE_OBJCOPY}" -O ihex "$<TARGET_FILE:stm32_framework>" "${CMAKE_CURRENT_BINARY_DIR}/stm32_framework.hex"
 COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:stm32_framework>" "${CMAKE_CURRENT_BINARY_DIR}/stm32_framework.bin"
 COMMAND "${CMAKE_SIZE}" "$<TARGET_FILE:stm32_framework>")
