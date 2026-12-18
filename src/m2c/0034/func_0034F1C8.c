#include "common.h"
#include "m2c_macros.h"
f32 func_0036F4D4(void *);
f32 func_0036F548(M2C_UNK *, f32, f32);
extern M2C_UNK D_00698E48;
f32 func_003317FC(f32);
f32 func_0057F64C(f32);

/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_0034F1C8(void *arg0) {
    typedef f32 (*Curve)(f32);
    Curve var_t7;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x20);
    temp_f0 = M2C_FIELD(temp_s2, f32 *, 0x100);
    M2C_FIELD(temp_s2, s32 *, 0xF4) = 0;
    M2C_FIELD(temp_s2, f32 *, 0x104) = M2C_FIELD(temp_s2, f32 *, 0x108) = temp_f0;
    M2C_FIELD(temp_s2, s32 *, 0xF0) = 0;

    temp_f20 = func_0036F548(&D_00698E48, 0.8f, 1.5f);
    if (func_0036F4D4(&D_00698E48) < 0.5f) {
        var_t7 = &func_003317FC;
    } else {
        var_t7 = &func_0057F64C;
    }
    M2C_FIELD(arg0, f32 *, 0xE4) = temp_f20;
    temp_f1 = EE_fminn(0.0f, temp_f20);
    M2C_FIELD(arg0, f32 *, 0xF0) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0xEC) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0xE0) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xF4) = 1.0f;
    {
        /* matching device: keep the store value in t7 until the address is ready. */
        register __typeof__(M2C_FIELD(arg0, Curve *, 0xE8)) value asm("t7") = var_t7;
        __asm__("" : "+r"(value));
        M2C_FIELD(arg0, Curve *, 0xE8) = value;
    }
    M2C_FIELD(temp_s2, f32 *, 0x400) = 1.0f;
}
