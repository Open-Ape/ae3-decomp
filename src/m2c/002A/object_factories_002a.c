#include "common.h"

void *_Znwj(u32);
void func_0053CA28(void *, s32, s32, s32, u8, u8);

void func_002A7994(void **out, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5)
{
    void *entry = _Znwj(0x100);
    func_0053CA28(entry, arg1, arg2, arg3, arg4, arg5);
    *out = entry;
}

void func_002A7A24(void **out, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5)
{
    void *entry = _Znwj(0x100);
    func_0053CA28(entry, arg1, arg2, arg3, arg4, arg5);
    *out = entry;
}
