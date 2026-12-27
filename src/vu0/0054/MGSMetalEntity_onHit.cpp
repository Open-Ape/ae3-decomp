#include "game/entity/MGSMetalEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix { Vec x, y, z, pos; };

static inline s64 serialOf(const Hit *hit) { return hit->serial; }

extern "C" {
extern u8 D_00740DA0[];
void Matrix_construct(Matrix *);
s32 MGSBombEntity_isBomb(void *);
void boss_ColorFlash_start(void *, void *, f32, f32);
s128 simd_normalize(s128);
s128 simd_withW(s128, f32);
void Matrix_invert(Matrix *, const Matrix *);
void MGSMetalBody_pushCorners(MGSMetalBody *, s128, f32);
}

/* matching device: use the VU accumulator for XYZ and clear W separately. */
static inline Vec Cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    Vec z = unit;
    return __builtin_mips5900_vmulbc(8, z, z, 1, v);
}

static inline Vec UnitY()
{
    /* matching device: reserve a VU destination for the two masked writes. */
    Vec v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.pos, v, 8, t);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" s32 MGSMetalEntity_onHit(MGSMetalEntity *self, Entity *source, s32, const Hit *hit)
{
    Matrix m;
    Matrix_construct(&m);
    MGSMetalBody *body = &self->body;
    if (!(self->body.flags & 0x20000000) || self->body.serial == serialOf(hit) || self->body.stun > 0.0f)
        return 0;
    if ((bool)(self->body.options & 1) && !MGSBombEntity_isBomb(source))
        return 0;
    body->serial = hit->serial;
    boss_ColorFlash_start(body->hitEffect, D_00740DA0, 1.0f, 1.0f);
    body->health -= (s32)hit->power;
    if (!(body->flags & 0x40000000) && body->health < 0) {
        body->mode = 0x23;
        body->flags |= 0x40000000;
    }
    s128 point = setW(hit->position, 1.0f);
    m.z = (Vec)simd_normalize(self->body.direction);
    Vec side = Cross(UnitY(), m.z);
    s128 x = simd_normalize((s128)side);
    m.x = (Vec)x;
    m.y = Cross(m.z, (Vec)x);
    m.pos = (Vec)simd_withW(self->body.position, 1.0f);
    Matrix_invert(&m, &m);
    Vec local = transform(m, (Vec)point);
    MGSMetalBody_pushCorners(body, (s128)local, hit->power * 0.14999999f);
    body->flash = 2.0f;
    if (hit->power > 15.0f)
        body->stun = 1.0f;
    return 1;
}
