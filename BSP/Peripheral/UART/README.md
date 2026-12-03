# BSP/Peripheral/UART

已有 UART 驱动。多个 USART 实例共用接口，各自拥有收发队列与状态。DMA 扩展归此模块，复杂时再拆内部实现文件。
