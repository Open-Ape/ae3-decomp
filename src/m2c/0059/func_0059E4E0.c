#include "common.h"
#include "m2c_macros.h"
void * func_00344D90();
void func_00345520(void *, f32);
f32 func_0036F548(void *, f32, f32);
void func_0059E768();
extern M2C_UNK D_00698E48;
f32 func_0057F64C(f32);
f32 func_0057F658(f32);

/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_0059E4E0(void *arg0) {
    f32 zero = 0.0f;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f21;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(temp_s0), void **, 8), void **, 0x148), f32 *, 0x34) = 1.0f;
    func_00345520(temp_s0, -78.0f);
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    temp_f0 = func_0036F548(&D_00698E48, -0.05235987f, 0.05235987f);
    M2C_FIELD(arg0, f32 *, 0x128) = zero;
    M2C_FIELD(arg0, f32 *, 0x5C) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x134) = zero;
    M2C_FIELD(arg0, f32 *, 0x138) = zero;
    M2C_FIELD(arg0, f32 *, 0x13C) = 0.3f;
    M2C_FIELD(arg0, f32 *, 0x12C) = 0.7f;
    M2C_FIELD(arg0, f32 *, 0x128) = EE_fminn(0.0f, 0.7f);
    M2C_FIELD(arg0, f32 (**)(f32), 0x130) = &func_0057F658;
    if ((u32) (M2C_FIELD(M2C_FIELD(temp_s0, void **, 0x40C), s32 *, 0x18) - 0x10) >= 2U) {
        temp_f21 = func_0036F548(&D_00698E48, 0.3f, 1.0f);
        temp_f20 = func_0036F548(&D_00698E48, 0.25f, 0.5f);
        temp_f0_2 = func_0036F548(&D_00698E48, 0.4f, 0.6f);
        M2C_FIELD(arg0, f32 *, 0x1F0) = temp_f21;
        temp_f1 = EE_fminn(0.0f, temp_f0_2);
        /* matching device: constrain the lifetime of arg0. */
        __asm__("" : "+r"(arg0));
        M2C_FIELD(arg0, f32 *, 0x1F4) = temp_f20;
        M2C_FIELD(arg0, f32 *, 0x1E0) = temp_f1;
        M2C_FIELD(arg0, f32 (**)(f32), 0x1E8) = &func_0057F64C;
        M2C_FIELD(arg0, f32 *, 0x1EC) = temp_f21;
        M2C_FIELD(arg0, f32 *, 0x1E4) = temp_f0_2;
    }
    M2C_FIELD(arg0, f32 *, 0x200) = zero;
    func_0059E768(arg0);
    M2C_FIELD(arg0, _Bool *, 0x1D2) = 0;
}
