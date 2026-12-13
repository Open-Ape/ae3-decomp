#include "common.h"

void *_Znwj(u32);
void func_00556D60(void *, s32, s128, u8);
void func_00556F3C(void *, s32, s128, s32, s32);
void func_005576F4(void *, s32, s128, s32, u8, s32);
void func_0055EDD8(void *, s32, u8, s32, s32, s32);

void *func_0030C21C(s32 arg0, s128 arg1, u8 arg2)
{
    void *entry = _Znwj(0x70);
    func_00556D60(entry, arg0, arg1, arg2);
    return entry;
}

void *func_0030C280(s32 arg0, s128 arg1, s32 arg2)
{
    void *entry = _Znwj(0x80);
    func_00556F3C(entry, arg0, arg1, arg2, 0);
    return entry;
}

void *func_0030C2E8(s32 arg0, s128 arg1, u8 arg2, s32 arg3)
{
    void *entry = _Znwj(0x40);
    func_005576F4(entry, arg0, arg1, arg3, arg2, 0);
    return entry;
}

void *func_0030CF1C(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    void *entry = _Znwj(0x70);
    func_0055EDD8(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}
