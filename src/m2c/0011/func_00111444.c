#include "common.h"

void *_Znwj(u32);
void func_00457E30(void *, s32, s32, s128, s128, s32);

void *func_00111444(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x130);
    func_00457E30(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}
