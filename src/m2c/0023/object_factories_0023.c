#include "common.h"

void *_Znwj(u32);
void BulletEntity_006AEAB8_construct(void *, s32, s32, s128, s128, s32);
void MissileEntity_construct(void *, s32, s32, s128, s128, s32, s32);
void GrenadeEntity_construct(void *, s32, s32, s128, s128);
void StoneEntity_006AEA10_construct(void *, s32, s32, s128, s128, s32);
void ShockWaveEntity_construct(void *, s32, s32, s128, s32);
void BananaTrapEntity_construct(void *, s32, s32, s128, s128, s32);
void ParalyzerEntity_construct(void *, s32, s32, s128, s128, s32);
void ReturnBulletEntity_construct(void *, s32, s32, s128, s128, s32, s32);
void ExploadeEntity_construct(void *, s32, s32, s128, s128, s32);

void *BulletEntity_006AEAB8_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x110);
    BulletEntity_006AEAB8_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *MissileEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5)
{
    void *entry = _Znwj(0x160);
    MissileEntity_construct(entry, arg0, arg1, arg2, arg3, arg4, arg5);
    return entry;
}

void *GrenadeEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3)
{
    void *entry = _Znwj(0x110);
    GrenadeEntity_construct(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *StoneEntity_006AEA10_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x190);
    StoneEntity_006AEA10_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *ShockWaveEntity_create(s32 arg0, s32 arg1, s128 arg2, s32 arg3)
{
    void *entry = _Znwj(0x110);
    ShockWaveEntity_construct(entry, arg0, arg1, arg2, arg3);
    return entry;
}

void *BananaTrapEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x130);
    BananaTrapEntity_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *ParalyzerEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0x160);
    ParalyzerEntity_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}

void *ReturnBulletEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4, s32 arg5)
{
    void *entry = _Znwj(0x390);
    ReturnBulletEntity_construct(entry, arg0, arg1, arg2, arg3, arg4, arg5);
    return entry;
}

void *ExploadeEntity_create(s32 arg0, s32 arg1, s128 arg2, s128 arg3, s32 arg4)
{
    void *entry = _Znwj(0xB0);
    ExploadeEntity_construct(entry, arg0, arg1, arg2, arg3, arg4);
    return entry;
}
