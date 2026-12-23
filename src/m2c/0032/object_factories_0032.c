#include "common.h"

void *_Znwj(u32);
void BulletEntity_hro_laser_construct(void *, s32, s32, s128, s128, s32, s32);
void func_00585BA4(void *, s32, s32, s128, s128, s32);
void func_0058C77C(void *, s32, s32, s128);
void func_00586C88(void *, s32, s128, u8);

void *BulletEntity_hro_laser_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5)
{
    void *entry = _Znwj(0x90);
    BulletEntity_hro_laser_construct(entry, arg0, arg1, arg2, arg3, arg4, arg5);
    return entry;
}

void *func_003277E4(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0xA0);
    func_00585BA4(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *func_00328E98(s32 arg0, s32 arg1, s128 arg2)
{
    void *entry = _Znwj(0x80);
    func_0058C77C(entry, arg0, arg1, arg2);
    return entry;
}

void *func_00327B38(s32 arg0, s128 arg1, u8 arg2)
{
    void *entry = _Znwj(0x80);
    func_00586C88(entry, arg0, arg1, arg2);
    return entry;
}
