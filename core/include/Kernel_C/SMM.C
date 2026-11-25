#include <mm.h>

#define u64 unsigned long long
#define JMP goto
#define MMIO_WRITE64(addr, val) (*(volatile u64 *)(addr) = (u64)(val))
#define MMIO_READ64(addr)       (*(volatile u64 *)(addr))

/* RAM bounds (adjust to match your target board / linker memory map) */
#define MEM_MIN 0x80200000ULL
#define MEM_MAX 0x88000000ULL

extern char __kernel_end[];

u64 last_address = 0;

/* ============================================================================
   1. Allocate & Wipe a 4KB Page (Strict 2-Register Loop, Zero Stack)
   ============================================================================ */
mm_block_t smm_alloc(void) {
    register u64 ptr   __asm__("a0") = last_address; /* Reg 1: page pointer */
    register u64 count __asm__("a1") = 512ULL;       /* Reg 2: 512 * 8 = 4096 bytes */

    if (ptr == 0) JMP alloc_done;

    /* Extract next free block BEFORE wiping the page */
    last_address = MMIO_READ64(ptr);

    /* Wipe entire 4096-byte page using only 2 registers */
zero_loop:
    if (count == 0) JMP zero_done;
    MMIO_WRITE64(ptr, 0ULL);
    ptr += 8ULL;
    count--;
    JMP zero_loop;

zero_done:
    /* Restore pointer back to the start of the 4KB page */
    ptr -= 4096ULL;

alloc_done:
    return (mm_block_t)ptr;
}

/* ============================================================================
   2. Verify Page Cleanliness (Returns 1 if all 4096 bytes are zero, 0 if dirty)
   ============================================================================ */
u64 smm_is_page_clean(u64 page_addr) {
    register u64 ptr   __asm__("a0") = page_addr; /* Reg 1: page pointer */
    register u64 count __asm__("a1") = 512ULL;    /* Reg 2: 512 * 8 = 4096 bytes */

scan_loop:
    if (count == 0) JMP page_is_clean;
    if (MMIO_READ64(ptr) != 0ULL) JMP page_is_dirty;
    ptr += 8ULL;
    count--;
    JMP scan_loop;

page_is_clean:
    return 1ULL;

page_is_dirty:
    return 0ULL;
}

/* ============================================================================
   3. Free a 4KB Page (1-Register Logic, Alignment & RAM Bounds Check)
   ============================================================================ */
void smm_free(mm_block_t block_ptr) {
    register u64 block __asm__("a0") = (u64)block_ptr;

    /* Reject NULL or addresses not aligned to 4096 bytes (0xFFF) */
    if (block == 0) JMP free_done;
    if ((block & 0xFFFULL) != 0) JMP free_done;

    /* Bounds check: reject addresses outside valid RAM pool [MEM_MIN, MEM_MAX) */
    if (block < MEM_MIN) JMP free_done;
    if (block >= MEM_MAX) JMP free_done;

    /* Valid page -> push onto free list */
    MMIO_WRITE64(block, last_address);
    last_address = block;

free_done:
    return;
}

/* ============================================================================
   4. Initialize Memory Pool (100% Flat Loop - Zero Function Calls Inside)
   ============================================================================ */
void smm_init(uintptr_t start, size_t size) {
    register u64 curr __asm__("a0") = VM_ROUNDUP((u64)__kernel_end);
    register u64 end  __asm__("a1") = (u64)start + (u64)size;
    u64 head = last_address;

init_loop:
    if (curr >= end) JMP init_finish;

    MMIO_WRITE64(curr, head);
    head = curr;
    curr += 4096ULL;
    JMP init_loop;

init_finish:
    last_address = head;
    kd_printf("smm: Initialized\n");
}
