#include "common.h"
#include "m2c_macros.h"

s32 func_0044BE58(s32, void *);
void func_0010CD14(void **);
void func_001043E8(void *, s32, s32);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_002460BC(void);
void func_002464B0(void *, s32, f32, f32);

/* Each entry in the inferred ring occupies five quadwords. */
typedef struct { s128 data[5]; } Entry;

/* matching device: preserve the byte test through an inline predicate. */
static inline _Bool isEnabled(void *self)
{
    return M2C_FIELD(self, u32 *, 0x4C) < 2U;
}

s32 boss_StartDemoSP2_onHit(void *self, s32 arg1, s32 arg2, Entry *source)
{
    Entry *ring = self + 0x830;
    if (!isEnabled(self))
        return 0;
    if (!func_0044BE58((s32)ring, source))
        return 0;
    s32 state = M2C_FIELD(self, s32 *, 0x58);
    s32 index = M2C_FIELD(self, s32 *, 0xAB0);
    Entry *dest = (Entry *)(M2C_FIELD(ring, s32 *, 0x280) * 0x50 + (s32)ring);
    M2C_FIELD(self, s32 *, 0xAB0) = index == 7 ? 0 : index + 1;
    *dest = *source;
    /* matching device: complete the ring copy before loading the two floats. */
    asm("" ::: "memory");
    f32 value = M2C_FIELD(self, f32 *, 0x17C) - M2C_FIELD(source, f32 *, 0x20);
    M2C_FIELD(self, f32 *, 0x17C) = value;
    if (state == 1 && value <= 0.0f)
        func_001043E8(self, 2, 1);
    func_0020C0F8(1.5f, 1.5f, 0.5f, 0.0f);
    func_0010CD14(self + 0x5A0);
    func_0010CD14(self + 0x620);
    func_002464B0(self + 0x7F0, func_002460BC(), 0.65f, 1.0f);
    return 1;
}
