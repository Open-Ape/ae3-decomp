// malloc: the allocator entry of the C library with interrupts disabled around it.
#include "common.h"

int DIntr(void);
s32 EIntr(void);
void *func_00102018(u32 bytes);

void *malloc(u32 bytes)
{
    int enabled = DIntr();
    void *mem = func_00102018(bytes);
    if (enabled) {
        EIntr();
    }
    return mem;
}
