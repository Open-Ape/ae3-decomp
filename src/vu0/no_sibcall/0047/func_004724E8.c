/* matching device: -mvu0-use-vf1-vf31 and -fno-optimize-sibling-calls retain the vector offsets and shared exit. */
/* Position, direction and timing roles are inferred from the vector and scalar updates. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
f32 func_001044B8(void *, s32);
s128 func_001063BC(s128);
s128 func_0010694C(s128, s128, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0010EFE0(void *, const char *);
s32 func_0047439C(void *, s32);
void boss_FireWave_construct(void *, s128, s128);
extern const char D_006BE900[];

/* matching device: keep both the forward argument and the scaled offset in VU registers. */
static inline s128 offset(u8 *self, f32 distance)
{
    v4sf forward = M2C_FIELD(self, v4sf *, 0x100);
    v4sf position = M2C_FIELD(self, v4sf *, 0xF0);
    v4sf step = __builtin_mips5900_vmulf(15, forward, distance, forward);
    return (s128)__builtin_mips5900_vadd(15, position, step, position);
}

void func_004724E8(u8 *self)
{
    s32 mode = -1;
    s32 next;
    f32 duration, target;
    u8 *control;
    u8 *second;

    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f))
        mode = M2C_FIELD(self, s32 *, 0x60);
    switch (mode) {
    case 0:
        control = self + 0x1380;
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006BE900);
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0x540);
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0x620);
        target = 4.0f;
        f32 span = 2.0f;
        M2C_FIELD(self, f32 *, 0x7EC) = target;
        M2C_FIELD(self, f32 *, 0x7E8) = span;
        M2C_FIELD(self, f32 *, 0x7F0) = (target - M2C_FIELD(self, f32 *, 0x7E4)) / span;
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 1.35f;
        func_0010A73C(control, 0);
        func_0010A744(control, 0);
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 0;
        break;
    case 3:
        next = func_0047439C(self, 0);
        M2C_FIELD(self, _Bool *, 0x13A4) = 0;
        M2C_FIELD(self, _Bool *, 0x13A5) = 0;
        func_001043E8(self, next, 1);
        break;
    case 2:
        func_00104470(self, 1);
        second = self + 0x1380;
        func_0010CD9C(M2C_FIELD(self, u8 **, 0x5F0) + 0x540);
        func_0010CD9C(M2C_FIELD(self, u8 **, 0x5F0) + 0x620);
        duration = 2.0f;
        M2C_FIELD(self, f32 *, 0x7EC) = 0.0f;
        M2C_FIELD(self, f32 *, 0x7E8) = duration;
        M2C_FIELD(self, f32 *, 0x7F0) = -M2C_FIELD(self, f32 *, 0x7E4) / duration;
        func_0010D080(M2C_FIELD(self, u8 **, 0x5F0) + 0xA80, offset(self, 10.0f));
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0xA80);
        boss_FireWave_construct(_Znwj(0x400), offset(self, 30.0f), (s128)M2C_FIELD(self, v4sf *, 0x100));
        /* matching device: end the live range in $f0. */
        __asm__ volatile ("" : : : "$f0");
        func_0010A73C(second, 1);
        func_0010A744(second, 1);
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0x1260);
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0x1DB0);
        func_0010CD14(M2C_FIELD(self, u8 **, 0x5F0) + 0x2630);
        M2C_FIELD(self, _Bool *, 0x78) = 1;
        M2C_FIELD(self, s32 *, 0x74) = 0;
        break;
    case 1:
        M2C_FIELD(self, s128 *, 0x100) = func_0010694C(M2C_FIELD(self, s128 *, 0x100), func_001063BC(M2C_FIELD(self, s128 *, 0xF0)), 0.1f);
        if (func_001044B8(self, 1) >= 0.35f)
            func_00104470(self, 1);
        break;
    }
}
