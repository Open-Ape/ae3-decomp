#include "common.h"

void *_Znwj(u32);
void func_004F30BC(void *, s32, s32, s128, s128, s32);
void func_004F36A4(void *, s32, s32, s128, s128, s32, s32);
void func_004F3C94(void *, s32, s32, s128, s128);
void func_004F4154(void *, s32, s32, s128, s128, s32);
void func_004F4924(void *, s32, s32, s128, s32);
void func_004F4C60(void *, s32, s32, s128, s128, s32);
void func_004F506C(void *, s32, s32, s128, s128, s32);
void func_004F5444(void *, s32, s32, s128, s128, s32, s32);
void func_004F58DC(void *, s32, s32, s128, s128, s32);

void *func_00238F04(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x110);
    func_004F30BC(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *func_00238F88(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5)
{
    void *entry = _Znwj(0x160);
    func_004F36A4(entry, arg0, arg1, arg2, arg3, arg4, arg5);
    return entry;
}

void *func_0023901C(s32 arg0, s32 arg1, s128 arg2, s128 arg3)
{
    void *entry = _Znwj(0x110);
    func_004F3C94(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *func_00239090(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x190);
    func_004F4154(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *func_00239114(s32 arg0, s32 arg1, s128 arg2, s32 arg3)
{
    void *entry = _Znwj(0x110);
    func_004F4924(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *func_00239188(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x130);
    func_004F4C60(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *func_0023920C(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x160);
    func_004F506C(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *func_00239290(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5)
{
    void *entry = _Znwj(0x390);
    func_004F5444(entry, arg0, arg1, arg2, arg3, arg4, arg5);
    return entry;
}

void *func_00239324(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0xB0);
    func_004F58DC(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}
