#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0.w supplies the numerator for vrsqrt. */
register v4sf vz asm("vf0");

struct Obj {
    u8 pad[0x400];
    f32 blend;
    u8 pad404[0x3E8];
    f32 f7EC;
    f32 f7F0;
    s32 mode;
    f32 f7F8;
    f32 f7FC;
    f32 f800;
    u8 pad804[0xC];
    v4sf direction;
};

extern "C" void PlayerBody_startSlide(Obj *, f32);

extern "C" void PlayerBody_startPush(Obj *o, v4sf dir, s32 mode, f32 a, f32 b)
{
    v4sf d = __builtin_mips5900_vmul(15, dir, dir, dir);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));

    /* matching device: transfer the zero to f0 before vmulq. */
    register f32 zero asm("$f0") = 0.0f;

    v4sf n = __builtin_mips5900_vmulf(15, dir, inv, dir);

    o->f800 = a;
    /* matching device: limit the pending list to two and keep the reset stores in order. */
    __asm__ volatile("" : : "m"(o->f800) : "memory");
    *(volatile f32 *)&o->f7F8 = zero;
    *(volatile f32 *)&o->f7FC = zero;

    /* matching device: set the speed argument and store the mode before min.s. */
    register f32 arg asm("$f12");
    asm("mov.s %0,%2\n\tsw %3,%1"
        : "=f"(arg), "=m"(o->mode), "+f"(zero) : "r"(mode));
    o->f7F0 = b;
    o->direction = n;
    o->f7EC = zero <? b;
    /* matching device: keep f0 live so the minimum uses a separate register. */
    asm("" : "+f"(arg) : "f"(zero));
    PlayerBody_startSlide(o, arg);
    o->blend = b;
}
