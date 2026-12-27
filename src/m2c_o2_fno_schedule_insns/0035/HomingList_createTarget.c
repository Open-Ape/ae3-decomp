/* matching device: -O2 -G0 -fno-schedule-insns preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
M2C_UNK HomingTarget_showSight();
void AimTarget_construct_base(void *, s32, s32, f32);
extern M2C_UNK HomingTarget_vtable;

/* Makes the entry for an enemy that is marked for a homing shot and shows the sight on it. */
void *HomingList_createTarget(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 var_s2;
    s32 var_s3;
    void *temp_v0;
    void *var_s0;
    /* matching device: keep var_s1 in s1 across its uses. */
    register void *var_s1 asm("s1");

    var_s1 = arg3;
    __asm__("" : "+r"(var_s1));
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = _Znwj(0x80);
    var_s0 = temp_v0;
    AimTarget_construct_base(temp_v0, var_s2, var_s3, M2C_FIELD(var_s1, f32 *, 0x20));
    M2C_FIELD(var_s0, s32 *, 0x70) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &HomingTarget_vtable;
    M2C_FIELD(var_s0, s16 *, 0x6E) = -1;
    M2C_FIELD(var_s0, s16 *, 0x6C) = -1;
    M2C_FIELD(var_s0, s8 *, 0x74) = 1;
    HomingTarget_showSight(var_s0, 1);
    return var_s0;
}
