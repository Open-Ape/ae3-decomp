#include "common.h"

void *_Znwj(u32);
void func_004E0348(void *, s32, s128, s128, s128);

void func_0020D1B0(void **arr, s32 i, s32 arg0, s128 arg1, s128 arg2, s128 arg3)
{
    void **slot = (void **)(i * 4 + (s32)arr);

    if (*slot == 0) {
        void *entry = _Znwj(0x60);
        func_004E0348(entry, arg0, arg1, arg2, arg3);
        *slot = entry;
    }
}
