#include "common.h"

void *_Znwj(u32);
void func_0059BFC4(void *, s32, s32, u8, s32);
void func_005A111C(void *, s32, u8, f32);
void func_005AEEC8(void *, s32, s128, u8);

void *func_00335FD4(s32 arg0, s32 arg1, u8 arg2, s32 arg3)
{
    void *entry = _Znwj(0x180);
    func_0059BFC4(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *func_00339D88(s32 arg0, u8 arg1, f32 fp0)
{
    void *entry = _Znwj(0x100);
    func_005A111C(entry, arg0, arg1, fp0);
    return entry;
}

void *func_0033FDC4(s32 arg0, s128 arg1, u8 arg2)
{
    void *entry = _Znwj(0xD0);
    func_005AEEC8(entry, arg0, arg1, arg2);
    return entry;
}
