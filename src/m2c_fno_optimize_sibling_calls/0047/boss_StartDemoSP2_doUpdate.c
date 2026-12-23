/* matching device: -Os -G0 -fno-optimize-sibling-calls preserves the EE instruction selection and scheduling. */
#include "common.h"
#include "m2c_macros.h"

/* matching device: use the EE soft-double integer ABI for the math calls. */
s64 dpadd(s64, s64);
s64 dpmul(s64, s64);
f32 dptofp(s64);
s64 fptodp(f32);
s64 sine_bits(s64) __asm__("sin");
M2C_UNK func_0010E974(s32);
M2C_UNK func_002464D0(void *);
M2C_UNK func_0047D190(void *);
M2C_UNK func_0047D3B8(void *);
M2C_UNK func_0047D4FC(void *);

/* matching device: assemble the vertical offset one pair of lanes at a time. */
#define pair(a, b) ({ s128 out; __asm__("ppacw %0,%1,%2" : "=r"(out) : "r"(a), "r"(b)); out; })

void boss_StartDemoSP2_doUpdate(void *arg0) {
    f32 temp_f20;
    s128 *var_s3;
    s32 temp_a0;
    s64 temp_s1;
    s64 temp_s1_2;
    s32 temp_t6;
    s64 temp_v0;
    s32 var_s4;
    void *var_s2;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x128);
    if (temp_a0 != 0) {
        func_0010E974(temp_a0);
    }
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x58);
    switch (temp_t6) {
    case 1:
        func_0047D190(arg0);
        break;
    case 3:
        func_0047D4FC(arg0);
        break;
    case 2:
        func_0047D3B8(arg0);
        break;
    }
    var_s3 = arg0 + 0x150;
    var_s2 = arg0;
    var_s4 = 1;
    do {
        var_s4 -= 1;
        temp_f20 = M2C_FIELD(var_s2, f32 *, 0x170) + M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(var_s2, f32 *, 0x170) = temp_f20;
        var_s2 += 4;
        temp_s1 = dpmul(sine_bits(fptodp(temp_f20)), 0x801LL << 51 /* 3.0 in double precision */);
        temp_v0 = sine_bits(fptodp((temp_f20 * 0.5f) + 0.5f));
        temp_s1_2 = dpadd(temp_s1, dpadd(temp_v0, temp_v0));
        union { f32 f; s32 bits; } point;
        point.f = dptofp(dpadd(temp_s1_2, sine_bits(fptodp((temp_f20 * 3.5f) + 1.0f))));
        /* matching device: reuse s0 as the zero lane after dispatch. */
        register s32 zero asm("s0") = 0;
        __asm__("" : "+r"(zero));
        /* matching device: transfer the vertical offset to t6 before packing the lanes. */
        register s32 offset asm("t6") = point.bits;
        __asm__("" : "+r"(offset));
        *var_s3 = pair(pair(zero, zero), pair(offset, zero));
        var_s3++;
    } while (var_s4 >= 0);
    func_002464D0(arg0 + 0x7F0);
}
