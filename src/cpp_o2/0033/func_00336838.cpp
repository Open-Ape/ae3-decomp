#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Obj {
    u8 pad0[0x6C];
    void *f6C;
    u8 pad70[0x10];
    s32 f80;
    u8 pad84[0x2C];
    u128 fB0;
    u128 fC0;
    v4si fD0;
    u8 padE0[0xF4];
    bool f1D4;
};

extern f32 D_0069720C;
extern "C" void func_00344534(void *, s32);

extern "C" void func_00336838(Obj *o)
{
    /* matching device: retain the 32-byte local frame at -O2. */
    char buf[0x20];
    f32 zero;
    func_00344534(o->f6C, 1);
    o->f1D4 = false;
    o->f80 = 0;
    zero = 0.0f;
    D_0069720C = zero;
    /* matching device: finish the scalar stores before packing (0, 0, 1, 0). */
    asm("" : "+r"(o));
    /* matching device: reuse t6 for 1.0f and the upper pair. */
    register f32 one asm("t6") = 1.0f;
    v4si xy;
    register v4si zw asm("t6");
    asm("ppacw %0,%1,%1" : "=r"(xy) : "r"(zero));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(one));
    o->fD0 = __builtin_mips5900_ppacw(zw, xy);
    o->fC0 = 0;
    o->fB0 = 0;
}
