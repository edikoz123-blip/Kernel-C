/* Minimalist 5-Register Pure Flat RISC-V 64-bit Bootloader (boot.c) */
/* I didnt named the file correctly so sorry about it but can you check it out?
I did it on C language helped me to develop my skills even more and I want to give
you some things that can be helpful for you probably not because you are better than
me in every aspect but I want to feel useful for you so I try to do some upgrade and 
tryed to make it only JMPS and optimazed more well with less RAM usage also the SMM.C
hope this gonna help you my friend */
#define u8  unsigned char
#define u32 unsigned int
#define u64 unsigned long long

#define JMP                    goto
#define JMP                    goto 
#define JMP_REG(reg)           goto *(void *)(reg)

#define MMIO_WRITE8(addr, val) (*(volatile u8 *)(addr) = (u8)(val))
#define MMIO_READ8(addr)       (*(volatile u8 *)(addr))
#define CPU_WFI()              __asm__ volatile("wfi")

#define CSR_WRITE(csr, val)    __asm__ volatile("csrw " #csr ", %0" : : "r"(val))
#define CSR_ZERO(csr)          __asm__ volatile("csrw " #csr ", zero")

#define ATOMIC_SWAP32(addr, new_val, old_out) \
    __asm__ volatile("amoswap.w.aq %0, %2, (%1)" : "=r"(old_out) : "r"(addr), "r"(new_val) : "memory")

#define UART_BASE 0x10000000ULL
#define LOCK_ADDR 0x80210000ULL

extern u8 __bss_start[];
extern u8 __bss_end[];

struct boot_info {
    u64 hartid;
    u64 dtb;
};

__attribute__((noreturn, section(".startup")))
void start_bootloader(void) {
    /* Strict 5-Register Architecture */
    register u64 r0 __asm__("a0"); /* Reg 1: hartid */
    register u64 r1 __asm__("a1"); /* Reg 2: dtb -> reused as BSS start / UART base */
    u64 r2 = 0;                    /* Reg 3: BSS end / char to print */
    u64 r3 = 0;                    /* Reg 4: return label address */
    u64 r4 = 0;                    /* Reg 5: dedicated to core race lock */
    /* Auto-eliminated by GCC until used later */
    struct boot_info info = { .hartid = r0, .dtb = r1 };
    (void)info;

    /* =====================================================
       1. Core Filter & Atomic Core Race (Using Reg 5: r4)
       ===================================================== */
    if (r0 != 0) JMP stall_hart;

    ATOMIC_SWAP32(LOCK_ADDR, 1, r4);
    if (r4 != 0) JMP stall_hart;    //yeah we need it for the race between the cores

    /* =====================================================
       2. CPU Lockdown
       ===================================================== */
    CSR_ZERO(satp);
    __asm__ volatile("sfence.vma");
    CSR_ZERO(sscratch);
    CSR_ZERO(sie);
    CSR_ZERO(sip);
    CSR_ZERO(scounteren);
    CSR_WRITE(stvec, (u64)&&panic_trap);

    /* =====================================================
       3. Clear BSS Memory (Reusing r1 and r2)
       ===================================================== */
    r1 = (u64)__bss_start;
    r2 = (u64)__bss_end;

bss_loop:
    if (r1 >= r2) JMP uart_setup;
    MMIO_WRITE8(r1, 0);
    r1++;
    JMP bss_loop;

    /* =====================================================
       4. Print "OK\n" (r1 = UART_BASE, r2 = char, r3 = ret)
       ===================================================== */
uart_setup:
    r1 = UART_BASE;

    r2 = 'O';
    r3 = (u64)&&print_k;
    JMP uart_putc_routine;

print_k:
    r2 = 'K';
    r3 = (u64)&&print_nl;
    JMP uart_putc_routine;

print_nl:
    r2 = '\n';
    r3 = (u64)&&boot_done;
    JMP uart_putc_routine;

boot_done:
    CPU_WFI();
    JMP boot_done;

    /* =====================================================
       Shared Routine: UART Print (Uses r1 + 5 for LSR)
       ===================================================== */
uart_putc_routine:
    if ((MMIO_READ8(r1 + 5) & 0x20) == 0) JMP uart_putc_routine;
    MMIO_WRITE8(r1, r2);
    JMP_REG(r3);

    /* =====================================================
       Trap Handler & Secondary Hart Stall
       ===================================================== */
panic_trap:
    MMIO_WRITE8(UART_BASE, '!');
    CPU_WFI();
    JMP panic_trap;

stall_hart:
    CPU_WFI();
    JMP stall_hart;
}

/* When compiled with -O2, GCC builds this without stack or register spilling
   by staying within 10 registers and using flat JMPs instead of function calls.
   Once the debug printers and BSS loop are removed, this runs with zero RAM usage. 
   I know there some usage of RAM but when we gonna take out the printers there wont
   be anymore */

