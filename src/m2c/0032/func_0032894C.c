#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_0032593C(void *, u128, void *);
s32 func_00350970(void);
void func_0058C2C4(void *, void *);
/* matching device: const constrains load placement for D_00697154. */
extern const s32 D_00697154;
extern void *D_00697CF4;
extern s32 D_006B2130;
extern s32 D_0070B6C0;
extern const s128 D_0070B6B0;
/* Allocates one of two state objects for its owner, depending on func_00350970. */
/* matching device: statement order found by search; it is the order the register allocator and scheduler see. */
void *func_0032894C(void *owner) {
    if (func_00350970() == 0) {
        void *s = _Znwj(0x180);
        void *manager;
        s32 ref;
        void *f0;
        s32 primary;
        f32 height;
        s32 secondary;
        func_0032593C(s, D_0070B6B0, M2C_FIELD(owner, void **, 4));
        M2C_FIELD(s, f32 *, 0x124) = 0.6f;
        manager = D_00697CF4;
        f0 = M2C_FIELD(manager, void **, 0xF0);
        M2C_FIELD(s, s32 *, 0x158) = 0;
        ref = D_00697154;
        height = M2C_FIELD(f0, f32 *, 0x4C);
        M2C_FIELD(s, f32 *, 0x144) = 22.0f;
        secondary = ref + 0x84;
        M2C_FIELD(s, s32 *, 0x168) = (s32)owner;
        M2C_FIELD(s, f32 *, 0x14C) = height;
        M2C_FIELD(s, s32 **, 0) = &D_006B2130;
        M2C_FIELD(s, f32 *, 0x148) = 31.0f;
        primary = ref + 0xE0;
        M2C_FIELD(s, s32 *, 0x150) = secondary;
#ifdef VERSION_SCPS_15096
        M2C_FIELD(s, s32 *, 0x154) = 0x2C;
#else
        M2C_FIELD(s, s32 *, 0x154) = 0x2D;
#endif
        M2C_FIELD(s, s32 **, 0x90) = &D_0070B6C0;
        M2C_FIELD(s, f32 *, 0x9C) = 17.0f;
        M2C_FIELD(s, f32 *, 0xA4) = 0.2f;
        M2C_FIELD(s, f32 *, 0xA0) = 22.0f;
        M2C_FIELD(s, s32 *, 0x120) = primary;
        M2C_FIELD(s, f32 *, 0xF8) = 34.0f;
        M2C_FIELD(s, s32 *, 0xB4) = 0x35;
        M2C_FIELD(s, _Bool *, 0x98) = 0;
        M2C_FIELD(s, s32 *, 0x15C) = 1;
        return s;
    }
    {
        void *t = _Znwj(0x1C0);
        func_0058C2C4(t, owner);
        return t;
    }
}
