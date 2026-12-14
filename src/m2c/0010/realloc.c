// realloc: the reallocation entry of the C library with interrupts disabled around it.
#include "common.h"

int DIntr(void);
s32 func_0043FBF0(void);
void *func_0010272C(void *oldmem, u32 bytes);

void *realloc(void *oldmem, u32 bytes)
{
    int enabled = DIntr();
    void *mem = func_0010272C(oldmem, bytes);
    if (enabled) {
        func_0043FBF0();
    }
    return mem;
}
