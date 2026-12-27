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
Vec PlayerCamera_getTurnDirection(Camera *);
f32 easeInOutEarly(f32);
void PlayerCamera_turnTo(Camera *, Vec, f32 (*)(f32), f32);
f32 fastCos(f32);
f32 Vector_dot(Vec, Vec);

/* Starts a 0.45-second turn toward the supplied direction if it exceeds the angular tolerance in radians, or toward
 * the default direction when checking is disabled. */
/* matching device: -fno-optimize-sibling-calls keeps both paths on the shared call. */
void PlayerCameraInterface_turnTo(Owner *p, bool check, Vec dir, f32 angle)
{
    if (check) {
        Camera *cam = p->camera;
        Vec end = withY(cam->end, cam->endY);
        Vec start = withY(cam->start, cam->startY);
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        f32 dot = Vector_dot(dir, normalize(withY(delta, 0.0f)));
        int apply = dot < fastCos(angle);
        if (apply & 0xFF)
            PlayerCamera_turnTo(p->camera, dir, easeInOutEarly, 0.45f);
    } else {
        Vec current = PlayerCamera_getTurnDirection(p->camera);
        PlayerCamera_turnTo(p->camera, current, easeInOutEarly, 0.45f);
    }
}
}
