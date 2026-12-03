# 工具链与工程入口

## GCC

需要CMake>=3.22、Ninja和ARM GCC。ARM_GCC_ROOT指向含bin目录的安装根目录，或将arm-none-eabi-gcc加入PATH。不在工程中写入个人绝对路径。

在工程根目录运行：

    cmake --preset Debug
    cmake --build --preset Debug
    cmake --preset Release
    cmake --build --preset Release

输出位于build/Debug和build/Release，包含ELF、HEX、BIN、MAP。链接脚本READONLY节语法需要较新的GNU ld；本次基线为Arm GNU15.2.Rel1。完整复制工程后需重新配置，不复制旧CMakeCache。

## Keil AC5

打开Project/Keil/stm32_framework.uvprojx，选择匹配芯片的目标，例如F103C8_AC5_Debug或Release，共74个AC5目标。指定合法可用的ARM Compiler5.06，目标已启用C99。固件使用本地SPL/CMSIS和scatter，不依赖RTE生成库。设备下载算法和调试器需按安装环境选择。

输出位于build/F103ZE_AC5_Debug或Release，默认生成AXF/HEX；需要BIN时使用安装中的fromelf。AC5启动文件为ST原始ARMASM文件，原始栈1KB、堆512B保留，不代表框架使用动态分配；实际C栈余量需上板验证。

## EIDE

打开根目录stm32_framework.code-workspace，安装/启用cl.eide。配置GCC或AC5工具链路径。现有37个芯片配置、每个4种构建组合，共148个目标。完整列表见 MCU_TARGETS.md；首次选择与实物匹配的目标，例如 F103C8_GCC_Debug。

EIDE虚拟分组按磁盘目录组织，列出源码、头文件、Config、Docs、Tests等架构内容。显示不代表参与编译：Tests、未使用的官方库源码和另一编译器的启动/重定向在各固件目标中明确排除。build、缓存及隐藏的IDE元数据不加入架构树。

Compiler与Startup均位于Platform下，不存在额外的Compiler_GCC、Compiler_AC5、Startup_GCC、Startup_AC5架构层。两个编译器需要各自的启动汇编格式与运行库重定向；每个目标只编译其中一套。

目标是保存好的一组编译配置。GCC/AC5表示编译器，Debug/Release表示优化与符号选项；切换目标会选择对应配置，并输出到独立build/<目标>。切换本身不烧录、不改变应用运行状态。改换编译器或模式后建议重新构建，并在在线调试时选择匹配该目标的固件。

EIDE Debug使用O0且保留调试符号，便于单步观察变量；GCC Release使用Os、AC5 Release使用O2，并关闭调试符号。Release是发布构建，不是另一种调试方法；它不会自动关闭APP_DEMO_ENABLE等应用宏。

如果项目树仍显示旧分组，刷新EIDE面板，必要时重新打开工作区。VSCode资源管理器可直接查看磁盘完整目录。新增文件后仍需维护EIDE虚拟分组和参与编译设置；发行包维护时可运行tools/refresh_eide_view.mjs重建视图并保持原有编译文件集合。

需要命令行复现时安装Node.js，并运行：

    node Project/EIDE/build.mjs F103ZE_GCC_Debug --rebuild
    node Project/EIDE/build.mjs F103ZE_GCC_Release --rebuild

该脚本读取同一个eide.yml，调用已安装扩展的unify_builder及模型，不调用CMake。可设置EIDE_EXTENSION_DIR、ARM_GCC_ROOT；AC5命令行构建设置AC5_ROOT为包含bin的合法安装目录。环境自动探测不写入项目配置。

launch.json为每个芯片提供GCC Debug/Release调试入口，使用ST-Link/OpenOCD，需要先构建对应目标。VSCode运行调试下拉框也需选择同名芯片与模式；此下拉框不随EIDE构建目标自动切换。AC5调试优先使用MDK，或在确认Cortex-Debug支持当前AXF后另行配置；不将其标为已验证。

调试配置读取EIDE.ARM.GCC.InstallDirectory与EIDE.OpenOCD.ExePath。调试前在EIDE设置中填写实际安装路径；若默认值仍含嵌套变量，请改为明确路径，避免依赖Cortex-Debug进行二次变量展开。工程不保存你的个人工具路径。

EIDE独立版保留GCC的CMake作为交叉检查入口，但EIDE构建报告单独记录，不相互替代。

## PC测试

HostTests使用电脑上的GCC而非arm-none-eabi-gcc：

    cmake --preset HostTests
    cmake --build --preset HostTests
    ctest --preset HostTests

Keil专用版只提供HostTests这个CMake预设，固件使用MDK。HostTests是独立程序，不进入固件。
