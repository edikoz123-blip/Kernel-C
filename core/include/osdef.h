#ifndef _KRNL_OSDEF_
#define _KRNL_OSDEF_

#define NULL                   ((void *)0)

#if __SIZEOF_POINTER__ == 8
    typedef unsigned long long size_t;
    typedef unsigned long long uintptr_t;
    typedef long long          intptr_t;
#elif __SIZEOF_POINTER__ == 4
    typedef unsigned int       size_t;
    typedef unsigned int       uintptr_t;
    typedef int                intptr_t;
#else
    #error "Unsupported architecture type"
#endif


typedef unsigned char          uint8_t;
typedef unsigned short         uint16_t;
typedef unsigned int           uint32_t;
typedef unsigned long long     uint64_t;

typedef char                   int8_t;
typedef short                  int16_t;
typedef int                    int32_t;
typedef long long              int64_t;

#endif /* !_KRNL_OSDEF_! */