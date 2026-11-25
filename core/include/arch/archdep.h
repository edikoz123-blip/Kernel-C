#ifndef _ARCH_DEP_
#define _ARCH_DEP_

#ifdef _ARCH_RISCV_64_
#define SERIAL_UART_ADDRESS 0x10000000UL
#define MM_MAX_MEM          (256 * 1024 * 1024) /* hardcoded for now */
#define MM_START_ADDRESS    (0x80000000)
#endif

#endif /* !_ARCH_DEP_! */