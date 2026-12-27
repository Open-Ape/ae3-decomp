/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"
#include "game/enemies/enemy_MonkeyUfo.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair64 __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant lanes. */
register Vec vz asm("vf0");

/* Field names inferred from the probe calls and the grounded height. */
struct Hit {
    u128 point, normal;
    u8 pad20[0x2C - 0x20];
    bool found;
};

extern "C" void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);

static inline Words Vec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float bits without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Up()
{
    Vec up = __builtin_mips5900_vsub(13, vz, vz, up);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
}

static inline f32 GetY(u128 v)
{
    f32 y;
    /* matching device: read the second lane as a float. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline u128 WithY(u128 v, f32 y)
{
    u128 xy;
    u128 zw = (u128)__builtin_mips5900_pcpyud((Pair64)v, (Pair64)v);
    /* matching device: interleave the new y with the low lanes. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((Pair64)zw, (Pair64)xy);
}

/* Maintains the UFO's height above nearby ground, preserving the supplied position if the probe misses. */
extern "C" Vec enemy_MonkeyUfo_getHoverPosition(enemy_MonkeyUfo *self, const Vec *pos)
{
    Vec p = __builtin_mips5900_vsub(15, *pos, (Vec)Vec4(0.0f, self->height, 0.0f, 0.0f), p);
    Vec up = Up();
    up = __builtin_mips5900_vmulf(15, up, 10.0f, up);
    u128 base = (u128)p;
    Hit hit;
    Vec bottom = __builtin_mips5900_vsub(15, p, up, bottom);
    Vec top = __builtin_mips5900_vadd(15, p, up, top);
    LineHit_construct(&hit, top, bottom, 0, 0, 0);
    u128 ground;
    if (hit.found)
        ground = WithY(base, GetY(hit.point));
    else
        ground = base;
    Vec r = (Vec)ground;
    return __builtin_mips5900_vadd(15, r, (Vec)Vec4(0.0f, self->height, 0.0f, 0.0f), r);
}
