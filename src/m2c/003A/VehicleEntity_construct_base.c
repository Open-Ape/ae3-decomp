#include "common.h"
#include "m2c_macros.h"
void VehicleEntitySettings_constructCopy();
s32 Entity_construct_base();
void VehicleFlash_construct();
void VehicleExplosion_construct();
void VehicleWarpIn_construct();
s32 boss_HitHistory_construct();
extern void *D_0069A070;
extern s32 VehicleEntity_vtable;
extern s32 D_0071FD20;

void VehicleEntity_construct_base(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4) {
    Entity_construct_base(arg0, &D_0071FD20, arg2, arg3, 2);
    M2C_FIELD(arg0, s32 *, 0x58) = (s32) arg4;
    M2C_FIELD(arg0, s8 *, 0x5C) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &VehicleEntity_vtable;
    boss_HitHistory_construct(arg0 + 0x70);
    M2C_FIELD(arg0, s32 *, 0x300) = 0;
    VehicleEntitySettings_constructCopy(arg0 + 0x310, arg1);
    M2C_FIELD(arg0, void **, 0x750) = arg0;
    VehicleFlash_construct(arg0 + 0x754);
    VehicleExplosion_construct(arg0 + 0x770);
    VehicleWarpIn_construct(arg0 + 0x7A0);
    M2C_FIELD(arg0, f32 *, 0x60) = 100.0f;
    D_0069A070 = arg0;
    M2C_FIELD(arg0, f32 *, 0x64) = 100.0f;
}
