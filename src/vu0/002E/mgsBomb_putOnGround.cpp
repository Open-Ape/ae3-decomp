/* Moves a position to two units above the surface within five units above or below it. Returns whether there was one. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

struct Hit {
    Vec point;
    u8 pad[0x1C];
    u8 hit;
    u8 tail[3];
};

extern "C" {
/* matching device: the end points are passed as 128-bit integers. */
void LineHit_constructAnyRadius(Hit *, s128, s128, f32, s32, s32, s32);
s32 mgsBomb_putOnGround(Vec *pos);
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec up()
{
    Vec y = __builtin_mips5900_vsub(13, vz, vz, y);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, y);
}

static inline Vec setW(Vec v, f32 w)
{
    /* matching device: interleave the new W with the original XYZ. */
    s128 t = m2c_ee_ppacw_bits(w, (s128)v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

s32 mgsBomb_putOnGround(Vec *pos)
{
    Hit surface;
    LineHit_constructAnyRadius(&surface, raw(add(*pos, (Vec)m2c_ee_vec4_bits(0, 5.0f, 0, 0))),
                  raw(add(*pos, (Vec)m2c_ee_vec4_bits(0, -5.0f, 0, 0))), 0.0f, 0, 0, 0);
    if (surface.hit) {
        *pos = add(setW(surface.point, 1.0f), scale(up(), 2.0f));
        return 1;
    }
    return 0;
}
