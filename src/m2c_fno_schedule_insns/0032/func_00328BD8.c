/* matching device: -Os -G0 -fno-schedule-insns for this schedule. */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_0032593C(void *, u128, void *);
/* matching device: const constrains load placement for D_00697154. */
extern const s32 D_00697154;
extern void *D_00697CF4;
extern s32 D_006B20E0;
extern s32 D_0070B6C0;
extern s32 D_0070B720;
extern const s128 D_0070B750;
/* Allocates and sets up one move-state object for its owner. */
/* matching device: statement order found by search; it is the order the register allocator and scheduler see. */
void *func_00328BD8(void *owner) {
    void *s = _Znwj(0x170);
    void *manager;
    s32 ref;
    void *f0;
    s32 primary;
    f32 height;
    s32 secondary;
    func_0032593C(s, D_0070B750, M2C_FIELD(owner, void **, 4));
    manager = D_00697CF4;
    M2C_FIELD(s, f32 *, 0x124) = 2.0f;
    f0 = M2C_FIELD(manager, void **, 0xF0);
    ref = D_00697154;
    M2C_FIELD(s, s32 **, 0) = &D_006B20E0;
    height = M2C_FIELD(f0, f32 *, 0x24);
    primary = ref + 0xE0;
    M2C_FIELD(s, f32 *, 0x14C) = height;
    M2C_FIELD(s, f32 *, 0x144) = 11.0f;
    M2C_FIELD(s, f32 *, 0x148) = 16.0f;
#ifdef VERSION_SCPS_15096
    M2C_FIELD(s, s32 *, 0x154) = 0x2C;
#else
    M2C_FIELD(s, s32 *, 0x154) = 0x2D;
#endif
    secondary = ref + 0x84;
    M2C_FIELD(s, _Bool *, 0x98) = 0;
    M2C_FIELD(s, s32 **, 0x158) = &D_0070B720;
    M2C_FIELD(s, s32 **, 0x90) = &D_0070B6C0;
    M2C_FIELD(s, s32 *, 0x120) = primary;
    M2C_FIELD(s, s32 *, 0x150) = secondary;
    M2C_FIELD(s, f32 *, 0x9C) = 10.0f;
    M2C_FIELD(s, f32 *, 0xA0) = 13.0f;
    M2C_FIELD(s, _Bool *, 0xB8) = 1;
    M2C_FIELD(s, f32 *, 0xA4) = 0.17f;
    M2C_FIELD(s, s32 *, 0x15C) = 3;
    return s;
}
