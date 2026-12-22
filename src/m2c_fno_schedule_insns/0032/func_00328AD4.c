/* matching device: -Os -G0 -fno-schedule-insns for this schedule. */
#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
void func_0032593C(void *, u128, void *);
/* matching device: constrain load placement for D_00697154. */
extern const s32 D_00697154;
extern void *D_00697CF4;
extern s32 D_006B2108;
extern s32 D_0070B6C0;
extern const s128 D_0070B710;
extern s32 D_0070B720;

void *func_00328AD4(void *arg0) {
    void *temp_v0;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    temp_v0 = _Znwj(0x170);
    var_s0 = temp_v0;
    func_0032593C(temp_v0, D_0070B710, M2C_FIELD(var_s1, void **, 4));
    M2C_FIELD(var_s0, s32 *, 0x168) = (s32)var_s1;
    {
        /* Statement order found by search; sched1 is off for this file, so the order is the instruction order
           the register allocator sees. */
        void *manager = D_00697CF4;
        s32 ref = D_00697154;
        void *f0 = M2C_FIELD(manager, void **, 0xF0);
        s32 primary = ref + 0xE0;
        f32 height = M2C_FIELD(f0, f32 *, 0x2C);
        s32 secondary;
        M2C_FIELD(var_s0, s32 *, 0x120) = primary;
        secondary = ref + 0x84;
        M2C_FIELD(var_s0, s32 **, 0) = &D_006B2108;
        M2C_FIELD(var_s0, _Bool *, 0x98) = 0;
        M2C_FIELD(var_s0, f32 *, 0x14C) = height;
        M2C_FIELD(var_s0, s32 *, 0x150) = secondary;
    }
    M2C_FIELD(var_s0, f32 *, 0x144) = 9.0f;
    M2C_FIELD(var_s0, f32 *, 0x148) = 24.0f;
#ifdef VERSION_SCPS_15096
    M2C_FIELD(var_s0, s32 *, 0x154) = 0x2C;
#else
    M2C_FIELD(var_s0, s32 *, 0x154) = 0x2D;
#endif
    M2C_FIELD(var_s0, s32 **, 0x158) = &D_0070B720;
    M2C_FIELD(var_s0, s32 **, 0x90) = &D_0070B6C0;
    M2C_FIELD(var_s0, f32 *, 0x9C) = 4.0f;
    M2C_FIELD(var_s0, f32 *, 0xA0) = 20.0f;
    M2C_FIELD(var_s0, f32 *, 0xA4) = 0.25f;
    M2C_FIELD(var_s0, s32 *, 0x15C) = 2;
    return var_s0;
}
