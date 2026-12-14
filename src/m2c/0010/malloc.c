// malloc: the allocator entry of the C library with interrupts disabled around it.
#include "common.h"

int DIntr(void);
s32 func_0043FBF0(void);
void *func_00102018(u32 bytes);

void *malloc(u32 bytes)
{
    int enabled = DIntr();
    void *mem = func_00102018(bytes);
    if (enabled) {
        func_0043FBF0();
    }
    return mem;
}
