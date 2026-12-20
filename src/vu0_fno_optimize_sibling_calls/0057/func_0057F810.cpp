#include "common.h"

/* matching device: enable VU0 vector operations with -mvu0-use-vf1-vf31. */
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant 1.0 in W. */
register Vec unit asm("vf0");

static inline Vec withY(Vec v, f32 y)
{
    Words low;
    /* matching device: replace the Y lane and retain the other three words. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

/* Layout inferred from the two position loads and Y coordinate overrides. */
struct Camera {
    u8 pad[0xB0];
    Vec start;
    u8 gap[0x2C];
    f32 startY;
    u8 padF0[0x80];
    Vec end;
    u8 tail[0x2C];
    f32 endY;
};
struct Owner { u8 pad[8]; Camera *camera; };

extern "C" {
Vec func_0031F900(Camera *);
void func_003317FC(void);
void func_0031F994(Camera *, Vec, void (*)(void), f32);
f32 func_0036DBF4(f32);
f32 func_004748AC(Vec, Vec);

/* matching device: -fno-optimize-sibling-calls keeps both paths on the shared call. */
void func_0057F810(Owner *p, bool check, Vec dir, f32 angle)
{
    if (check) {
        Camera *cam = p->camera;
        Vec end = withY(cam->end, cam->endY);
        Vec start = withY(cam->start, cam->startY);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        f32 dot = func_004748AC(dir, normalize(withY(delta, 0.0f)));
        int apply = dot < func_0036DBF4(angle);
        if (apply & 0xFF)
            func_0031F994(p->camera, dir, func_003317FC, 0.45f);
    } else {
        Vec current = func_0031F900(p->camera);
        func_0031F994(p->camera, current, func_003317FC, 0.45f);
    }
}
}
