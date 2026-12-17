#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Obj {
    u8 pad[0x40];
    f32 f40;
    f32 f44;
    s32 f48;
    f32 f4C;
    f32 f50;
    s32 f54;
};

extern "C" void func_003319A4(Obj *, v4si, s32, f32);

extern "C" void func_00331C0C(Obj *o, v4si v, s32 c, f32 x)
{
    func_003319A4(o, v, c, x);
    f32 zero = 0.0f;
    f32 limit;
    s32 lane;
    /* matching device: keep the minimum and second-lane extraction together after the load. */
    asm("min.s %0,%2,%3\n\tsll %1,%4,0"
        : "=&f"(limit), "=&r"(lane)
        : "f"(zero), "f"(x), "r"(__builtin_mips5900_prot3w(v)), "f"(o->f4C));
    o->f40 = zero;
    /* matching device: stage the integer argument before its store. */
    __asm__("" : "+r"(c));
    o->f48 = c;
    o->f44 = x;
    o->f50 = o->f4C;
    o->f54 = lane;
    /* matching device: commit the minimum after the other field writes. */
    __asm__("" : "+f"(limit) : : "memory");
    o->f40 = limit;
}
