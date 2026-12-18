#include "common.h"
#include "m2c_macros.h"
s32 func_0033F318(void *, s32, s32);
f32 func_00344DC4(void *);
extern void *D_006971D8;

typedef int Vec __attribute__((vector_size(16)));
static inline s128 pack(s32 hi, s32 lo)
{
    s128 result;
    /* matching device: pack two scalar lanes with the EE ppacw instruction. */
    __asm__("ppacw %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo));
    return result;
}

s32 func_00597588(void *arg0)
{
    f32 temp_f0, temp_f0_2;
    s32 var_v0;
    void *temp_t4 = M2C_FIELD(arg0, void **, 0x20);
    /* matching device: retain the zero across the actor queries. */
    register s32 zero asm("s1") = 0;
    /* matching device: limit reordering at this point. */
    __asm__("" : "+r"(zero));
    s128 xy = pack(0x3FC00000, zero);
    s128 zw = pack(zero, zero);
    M2C_FIELD(temp_t4, s128 *, 0xD0) = (s128)__builtin_mips5900_ppacw((Vec)zw, (Vec)xy);
    if (M2C_FIELD(M2C_FIELD(temp_t4, void **, 4), s32 *, 0x10) != 1) {
        var_v0 = func_0033F318(temp_t4, 6, 0);
    } else {
        var_v0 = 0;
        if (func_00344DC4(temp_t4) >= 13.0f) {
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x168) - 0.8f;
            M2C_FIELD(arg0, f32 *, 0x168) = temp_f0;
            union { s32 i; f32 f; } value;
            value.i = zero;
            if (temp_f0 <= value.f) {
                M2C_FIELD(arg0, s32 *, 0x168) = zero;
                M2C_FIELD(arg0, f32 *, 0x144) = -1.0f;
            }
        }
        /* matching device: a local divisor retains div.s instead of folding the reciprocal. */
        f32 denom = 8.0f, q;
        q = M2C_FIELD(arg0, f32 *, 0x168) / denom;
        M2C_FIELD(D_006971D8, f32 *, 0xDC) = (f32) (q * 0.3f);
        M2C_FIELD(D_006971D8, f32 *, 0xE0) = 0.4f;
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x168);
        M2C_FIELD(M2C_FIELD(D_006971D8, void **, 0xC0), f32 *, 0x10) = temp_f0_2;
        M2C_FIELD(M2C_FIELD(D_006971D8, void **, 0xC4), f32 *, 0x10) = temp_f0_2;
    }
    return var_v0;
}
