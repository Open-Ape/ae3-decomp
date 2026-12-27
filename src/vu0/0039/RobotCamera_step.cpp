/* Follows the boss from behind and keeps the eye in front of any wall on the way. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the matrix products and field accesses. */
struct Matrix { Vec x, y, z, w; };
struct Hit {
    s128 point, normal;
    s32 fields[3];
    bool hit;
};
struct Owner {
    u8 pad0[0x8D4];
    bool active;
    Matrix body;
    u8 pad920[0x44];
    f32 zoom;
};
struct Camera {
    u8 pad0[0x30];
    s128 eye, target;
    u8 pad50[0x30];
    f32 zoom;
    u8 pad84[0x10];
    Owner *owner;
    bool ready;
    f32 nextZoom;
    s128 nextEye, nextTarget;
};

extern "C" void LineHit_construct(Hit *, Vec, s128, Owner *, s32, s32);

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline Vec transform(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, v, 8, w);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

/* The argument is read through a reference, so a later store waits for the load. */
static inline s128 withW(const s128 &r, f32 w)
{
    s128 v = r;
    s128 t = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

extern "C" void RobotCamera_step(Camera *self)
{
    Owner *owner = self->owner;
    if (owner->active) {
        Vec behind = transform(owner->body.x, owner->body.y, owner->body.z, owner->body.w,
                               (Vec)m2c_ee_vec4_bits(0.0f, 50.0f, -100.0f, 1.0f));
        Vec eyeNow = (Vec)withW(self->eye, 1.0f);
        Vec eye = add(scale(eyeNow, 0.5f), scale(behind, 0.5f));
        self->nextEye = (s128)eye;
        Vec targetNow = (Vec)withW(self->target, 1.0f);
        Vec ahead = transform(owner->body.x, owner->body.y, owner->body.z, owner->body.w,
                               (Vec)m2c_ee_vec4_bits(0.0f, 3.0f, 40.0f, 1.0f));
        Vec far = add(behind, scale(normalize(sub(ahead, behind)), 100.0f));
        Vec target = add(scale(targetNow, 0.5f), scale(far, 0.5f));
        self->nextTarget = (s128)target;
        self->nextZoom = owner->zoom * 0.05f + self->zoom * 0.95f;
        Hit hit;
        LineHit_construct(&hit, add(eye, scale(normalize(sub(target, eye)), 100.0f)), (s128)eye, owner, 4, 0);
        if (hit.hit)
            self->nextEye = hit.point;
        self->ready = true;
    }
}
