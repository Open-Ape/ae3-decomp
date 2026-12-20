/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, s32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline s128 SetW(s128 p)
{
    Words hi;
    /* matching device: combine Z with the homogeneous coordinate. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(p));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)p);
}

typedef float Vec __attribute__((vector_size(16)));

extern u8 D_00635548;
extern f32 D_00635488;
extern f32 D_006E0328;
void func_0031CAC4(void *);
s128 func_00331AA8(void *);
f32 func_00331948(void *);
void func_0031CED4(void *);

void func_0031C90C(u8 *self)
{
    if (D_00635548 || M2C_FIELD(*(void **)self, s32 (**)(void *), 0x1C)(self))
        return;

    func_0031CAC4(self);
    M2C_FIELD(*(void **)self, void (**)(void *), 0x28)(self);
    func_00331AA8(self + 0x1C0);
    func_00331948(self + 0x200);
    func_00331AA8(self + 0x100);
    func_00331948(self + 0x140);
    func_00331948(self + 0x274);
    func_00331948(self + 0x28C);

    Vec delta = M2C_FIELD(self, Vec *, 0x3E0);
    s128 a0 = M2C_FIELD(self, s128 *, 0x40);
    Vec a = (Vec)SetW(a0);
    /* matching device: use t6 for the input to the second W pack. */
    register s128 b0 asm("t6") = M2C_FIELD(self, s128 *, 0x30);
    Vec b = (Vec)SetW(b0);
    /* matching device: load the height in f0 so the addition can overwrite it. */
    register f32 height asm("$f0") = D_006E0328;
    f32 value = M2C_FIELD(self, f32 *, 0x298);
    /* matching device: reuse t6 for the first point after the W pack. */
    register s128 origP asm("t6") = M2C_FIELD(self, s128 *, 0x1D0);
    /* matching device: retain the second point in t7 while replacing Y. */
    register s128 origQ asm("t7") = M2C_FIELD(self, s128 *, 0x110);

    /* matching device: hold the low Y word in t3 through the two packs. */
    register s32 py asm("t3") = M2C_FIELD(self, s32 *, 0x20C);
    s32 qy = M2C_FIELD(self, s32 *, 0x14C);
    s128 p = SetY(origP, py);
    s128 q = SetY(origQ, qy);
    M2C_FIELD(self, f32 *, 0x84) = height + value;
    M2C_FIELD(self, f32 *, 0x80) = M2C_FIELD(self, f32 *, 0x268);
    M2C_FIELD(self, s128 *, 0x60) = q;
    M2C_FIELD(self, s128 *, 0x70) = p;
    M2C_FIELD(self, Vec *, 0x30) = __builtin_mips5900_vadd(15, b, delta, b);
    M2C_FIELD(self, Vec *, 0x40) = __builtin_mips5900_vadd(15, a, delta, a);
    func_0031CED4(self);
    M2C_FIELD(self, f32 *, 0x3A0) += D_00635488;
}
