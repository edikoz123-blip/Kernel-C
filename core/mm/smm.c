#include <mm.h>

extern char __kernel_end[];

mm_block_t last_address;

mm_block_t smm_alloc(void)
{
    mm_block_t block;

    if (last_address == NULL) {
        return NULL;
    }

    block = last_address;
    last_address = *(mm_block_t *)block;
    
    return block;
}

void smm_free(block)
mm_block_t block;
{
    if (block == NULL || (uintptr_t)block % sizeof(mm_block_t) != 0) {
        return;
    }

    *(mm_block_t *)block = last_address;
    last_address = block;
}

void smm_init(start, size)
uintptr_t start;
size_t size;
{
    uintptr_t i;
    uintptr_t address, end;
    
    address = VM_ROUNDUP((uintptr_t)__kernel_end);
    end = start + size;

    for (i = address; i < end; i += 4096) {
        smm_free((mm_block_t)i);
    }

    kd_printf("smm: Initialized\n");
}