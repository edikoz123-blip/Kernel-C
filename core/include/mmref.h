#ifndef _KRNL_MMREF_
#define _KRNL_MMREF_

#define MMWRITE8(addr, val)  *(volatile unsigned char *)(addr) = val
#define MMWRITE16(addr, val) *(volatile unsigned short *)(addr) = val
#define MMWRITE32(addr, val) *(volatile unsigned int *)(addr) = val
#define MMWRITE64(addr, val) *(volatile unsigned long long *)(addr) = val

#define MMREAD8(addr)        *(volatile unsigned char *)(addr)
#define MMREAD16(addr)       *(volatile unsigned short *)(addr)
#define MMREAD32(addr)       *(volatile unsigned int *)(addr)
#define MMREAD64(addr)       *(volatile unsigned long long *)(addr)

#endif /* !_KRNL_MMREF_! */