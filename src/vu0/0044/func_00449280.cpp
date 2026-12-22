#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: pair the low words after the high words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 reciprocal square root. */
register Vec unit asm("vf0");

/* Inferred from the three direction tests and the segment query. */
struct Hit { s128 point, normal; u8 gap[12]; bool hit; };
struct Object {
#ifdef VERSION_SCPS_15096
    u8 pad[0xF0];
#else
    u8 pad[0x100];
#endif
    Vec pos;
    s128 facing;
#ifdef VERSION_SCPS_15096
    u8 gap[0x1C3C];
#else
    u8 gap[0x1C5C];
#endif
    f32 angle, threshold, distance;
};

extern "C" {
s128 func_001063BC(s128);
s128 func_001070FC();
s128 func_00107080();
s128 func_00108830();
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_00107000(s128, s128);
f32 func_001062DC(s128);
Hit func_0029023C(s128, s128, void *, s32, s32);
void func_0044BEC0(Hit *);

s32 func_00449280(Object *p)
{
    if (!(func_00107000(p->facing, func_001063BC((s128)p->pos)) < p->angle))
        return 0;

    s32 far = func_001062DC((s128)p->pos) > p->distance;
    /* matching device: retain the byte mask on the distance result. */
    asm("" : "+r"(far));
    /* matching device: force a fresh return value after the comparison. */
    asm("" : : : "v0");
    if (!(u8)far)
        return 0;

    s128 from = func_001070FC();
    s128 look = func_00107080();
    Vec v = __builtin_mips5900_vsub(15, p->pos, (Vec)from, p->pos);
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1));
    Vec norm = __builtin_mips5900_vmulf(15, v, inv, v);

    if (func_00107000(look, (s128)norm) > p->threshold) {
        s128 to = func_00108830();
        Vec up = (Vec)func_0044BD3C(0.0f, 10.0f, 0.0f, 0.0f);
        Vec end = __builtin_mips5900_vadd(15, (Vec)to, up, up);
        Vec offset = (Vec)Pack(0.0f, 10.0f, 0.0f, 0.0f);
        Vec start = __builtin_mips5900_vadd(15, p->pos, offset, p->pos);
        Hit hit = func_0029023C((s128)start, (s128)end, 0, 0, 0);
        bool clear = !hit.hit;
        func_0044BEC0(&hit);
        if (clear)
            return 1;
    }
    return 0;
}
}
