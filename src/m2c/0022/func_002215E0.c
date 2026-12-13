#include "common.h"

void *_Znwj(u32);
void func_004E7D4C(void *, s32, s128, s128);

void *func_002215E0(s32 arg0, s128 arg1, s128 arg2)
{
    void *entry = _Znwj(0x80);
    func_004E7D4C(entry, arg0, arg1, arg2);
    return entry;
}
