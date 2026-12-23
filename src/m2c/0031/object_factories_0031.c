#include "common.h"

void *_Znwj(u32);
void DummyMonkeyEntity_construct(void *, s32, s128, s128, s32);
void func_00574428(void *, s32, s32, u8, s32, s32, s32);
void func_00574B70(void *, s32, s128, u8, u8);
void func_0057BAF8(void *, s32, s32, s128, u8);

void *DummyMonkeyEntity_create(s32 arg0, s128 arg1, s128 arg2, s32 arg3)
{
    void *entry = _Znwj(0x530);
    DummyMonkeyEntity_construct(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *func_003160E0(s32 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    void *entry = _Znwj(0x80);
    func_00574428(entry, arg0, arg1, arg2, arg3, arg4, arg5);
    return entry;
}

void *func_0031622C(s32 arg0, s128 arg1, u8 arg2, u8 arg3)
{
    void *entry = _Znwj(0x30);
    func_00574B70(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *func_0031759C(s32 arg0, s32 arg1, s128 arg2, u8 arg3)
{
    void *entry = _Znwj(0x70);
    func_0057BAF8(entry, arg0, arg1, arg2, arg3);
    return entry;
}
