#ifndef _KRNL_MM_
#define _KRNL_MM_

#include <osdef.h>

typedef void *mm_block_t;

mm_block_t smm_alloc(void);

void smm_free(mm_block_t block);

void smm_init(uintptr_t start, size_t size);

#endif /* !_KRNL_MM_! */