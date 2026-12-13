#include "common.h"

void *_Znwj(u32);
void func_005456BC(void *, s32, s128, s128, s32);
void func_00549958(void *, s32, s32, s128, s128, s128);
void func_00545FBC(void *, s32, s128, s128, f32, f32, f32, f32);
void func_005462F8(void *, s32, s32, s32, s32, s128, f32);

void *func_002C39A4(s32 arg0, s128 arg1, s128 arg2, s32 arg3)
{
    void *entry = _Znwj(0xC0);
    func_005456BC(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *func_002C9F7C(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s128 arg4)
{
    void *entry = _Znwj(0xF0);
    func_00549958(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *func_002C3FA4(s32 arg0, s128 arg1, s128 arg2, f32 fp0, f32 fp1, f32 fp2, f32 fp3)
{
    void *entry = _Znwj(0xA0);
    func_00545FBC(entry, arg0, arg1, arg2, fp0, fp1, fp2, fp3);
    return entry;
}

void *func_002C4048(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s128 arg4, f32 fp0)
{
    void *entry = _Znwj(0xC0);
    func_005462F8(entry, arg0, arg1, arg2, arg3, arg4, fp0);
    return entry;
}
