#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54(s32, s32, void *);
void func_00355A50(void *, s128, f32);
extern M2C_UNK D_0070B8E8;
extern M2C_UNK func_0057F644;

/* matching device: clamp with the EE floating-point minimum. */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

void func_0058E730(void *arg0) {
    f32 zero = 0.0f;
    u8 sp[0x40] __attribute__((aligned(16)));
    void *temp_s0;

    M2C_FIELD(arg0, _Bool *, 0x169) = 0;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, f32 *, 0x144) = zero;
    M2C_FIELD(arg0, _Bool *, 0x168) = 0;
    M2C_FIELD(temp_s0, f32 *, 0x154) = 1.0471973f;
    M2C_FIELD(temp_s0, f32 *, 0x15C) = -0.6981316f;
    M2C_FIELD(temp_s0, f32 *, 0x158) = 1.0471973f;
    M2C_FIELD(temp_s0, f32 *, 0x144) = EE_fminn(0.0f, 0.4f);
    M2C_FIELD(temp_s0, f32 *, 0x148) = 0.4f;
    M2C_FIELD(arg0, _Bool *, 0x16A) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x150) = 1;
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14C) = &func_0057F644;
    func_00355A50(temp_s0 + 0xE0, M2C_FIELD(arg0, s128 *, 0xC0), 10.471973f);
    func_0031ADC4((sp + 0x30), 1.0f, 40.0f);
    func_00350F54((s32)sp, (s32)&D_0070B8E8, (sp + 0x30));
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 2, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
}
