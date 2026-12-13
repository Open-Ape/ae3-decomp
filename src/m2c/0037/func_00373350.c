#include "common.h"

void *_Znwj(u32);
void func_005D1D80(void *, s32, s32, s32, u8, s32);

void *func_00373350(s32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4)
{
    void *entry = _Znwj(0xE0);
    func_005D1D80(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}
