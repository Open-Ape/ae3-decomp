#include "common.h"

void *_Znwj(u32);
void func_00525EE8(void *, s32, s128, s128, s128);

void *func_00292280(s32 arg0, s128 arg1, s128 arg2, s128 arg3)
{
    void *entry = _Znwj(0x620);
    func_00525EE8(entry, arg0, arg1, arg2, arg3);
    return entry;
}
