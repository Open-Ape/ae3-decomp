/* Four-lane arctangent of the quotient of two vectors, with the full sign handling of atan2. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }
static inline f32 getW(s128 v) { return getY(m2c_ee_pcpyud(v, 0)); }

static inline Vec vector(f32 x, f32 y, f32 z, f32 w) { return (Vec)m2c_ee_vec4_bits(x, y, z, w); }
static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }

/* Odd polynomial for atan(t) up to t^15, plus pi / 4. */
static inline Vec arctangent(Vec t, Vec low, Vec high, Vec quarter)
{
    Vec t2 = mul(t, t);
    Vec sum = __builtin_mips5900_vmulbc(15, t, low, 1, t);
    Vec t3 = mul(t2, t);
    sum = __builtin_mips5900_vmaddbc(15, sum, t3, low, 2, t3);
    Vec t4 = mul(t2, t2);
    Vec t5 = mul(t3, t2);
    sum = __builtin_mips5900_vmaddbc(15, sum, t5, low, 4, t5);
    Vec t6 = mul(t3, t3);
    Vec t7 = mul(t3, t4);
    sum = __builtin_mips5900_vmaddbc(15, sum, t7, low, 8, t7);
    Vec t8 = mul(t4, t4);
    Vec t9 = mul(t4, t5);
    sum = __builtin_mips5900_vmaddbc(15, sum, t9, high, 1, t9);
    Vec t11 = mul(t5, t6);
    sum = __builtin_mips5900_vmaddbc(15, sum, t11, high, 2, t11);
    Vec t13 = mul(t6, t7);
    sum = __builtin_mips5900_vmaddbc(15, sum, t13, high, 4, t13);
    Vec t15 = mul(t7, t8);
    sum = __builtin_mips5900_vmaddbc(15, sum, t15, high, 8, t15);
    return __builtin_mips5900_vmaddbc(15, sum, quarter, unit, 8, t);
}

extern "C" void func_0054C41C(s128 *out, s128 vy, s128 vx)
{
    f32 x[4], y[4], angle[4];
    s32 flags = 0;
    x[0] = getX(vx);
    x[1] = getY(vx);
    x[2] = getZ(vx);
    x[3] = getW(vx);
    y[0] = getX(vy);
    y[1] = getY(vy);
    y[2] = getZ(vy);
    y[3] = getW(vy);
    Vec low = vector(0.999999f, -0.333299f, 0.199465f, -0.139085f);
    Vec high = vector(0.09642f, -0.05591f, 0.021861f, -0.004054f);
    Vec quarter = vector(0.785398f, 0.785398f, 0.785398f, 0.785398f);
    for (s32 i = 0; i < 4; i++) {
        flags <<= 3;
        if (y[i] < 0.0f) {
            y[i] = -y[i];
            flags |= 4;
        }
        if (x[i] < 0.0f) {
            x[i] = -x[i];
            flags |= 2;
        }
        if (x[i] > y[i]) {
            angle[i] = (y[i] - x[i]) / (y[i] + x[i]);
        } else {
            angle[i] = (x[i] - y[i]) / (x[i] + y[i]);
            flags |= 1;
        }
    }
    Vec ratio = vector(angle[0], angle[1], angle[2], angle[3]);
    s128 result = raw(arctangent(ratio, low, high, quarter));
    angle[0] = getX(result);
    angle[1] = getY(result);
    angle[2] = getZ(result);
    angle[3] = getW(result);
    for (s32 i = 0; i < 4; i++) {
        flags <<= 3;
        if (flags & 0x1000) angle[i] = 1.5707964f - angle[i];
        if (flags & 0x2000) angle[i] = 3.1415927f - angle[i];
        if (flags & 0x4000) angle[i] = -angle[i];
    }
    *out = m2c_ee_vec4_bits(angle[0], angle[1], angle[2], angle[3]);
}
