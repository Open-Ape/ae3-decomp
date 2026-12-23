#include "common.h"

void *_Znwj(u32);
void MGSDogTagEntity_construct(void *, s32, s128, s128, s32);
void MGSMMissileEntity_construct(void *, s32, s32, s128, s128, s128);
void MGSGenBombEntity_construct(void *, s32, s128, s128, f32, f32, f32, f32);
void MGSGrenadeEntity_construct(void *, s32, s32, s32, s32, s128, f32);

void *MGSDogTagEntity_create(s32 arg0, s128 arg1, s128 arg2, s32 arg3)
{
    void *entry = _Znwj(0xC0);
    MGSDogTagEntity_construct(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *MGSMMissileEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s128 arg4)
{
    void *entry = _Znwj(0xF0);
    MGSMMissileEntity_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *MGSGenBombEntity_create(s32 arg0, s128 arg1, s128 arg2, f32 fp0, f32 fp1, f32 fp2, f32 fp3)
{
    void *entry = _Znwj(0xA0);
    MGSGenBombEntity_construct(entry, arg0, arg1, arg2, fp0, fp1, fp2, fp3);
    return entry;
}

void *MGSGrenadeEntity_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s128 arg4, f32 fp0)
{
    void *entry = _Znwj(0xC0);
    MGSGrenadeEntity_construct(entry, arg0, arg1, arg2, arg3, arg4, fp0);
    return entry;
}
