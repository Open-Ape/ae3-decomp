/* Moves an item along an arc: one curve gives the distance forward and the other gives the height. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Model { u8 pad0[0x50]; Vec forward; };

/* Inferred from this update. */
struct Curve {
    u8 pad0[0xC];
    f32 rise, fall;
};
struct Arc {
    Model *model;
    u8 pad4[0xC];
    Vec start, position, previous;
    Curve forward, height;
    bool reversed;
    u8 pad69[3];
    f32 time;
};

extern "C" {
extern const f32 game_pictureTime;
extern u8 D_00734110[];
f32 SpeedCurve_getDistance(const Curve *, f32);
void Puppet_setOptions(Model *, void *, s32, s32);
void Puppet_setUp(Model *, s128);
void Puppet_setPosition(Model *, const Vec *);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline s128 raw(Vec v) { return (s128)v; }

/* matching device: EE square root latency. */
static inline f32 root(f32 x)
{
    f32 r;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

static inline s128 setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: insert the new Y above X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}
static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec plus(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, b); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline Vec negate(Vec v)
{
    Vec zero;
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline Vec products(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, products(v), 1));
    return scale(v, inv);
}

extern "C" void enemyAttack_updatePuppetArc(Arc *self)
{
    if (!self->model) return;
    const Curve *forward = &self->forward;
    self->time += game_pictureTime;
    if (self->forward.rise + self->forward.fall <= self->time) {
        Puppet_setOptions(self->model, D_00734110, 0, 0);
        self->model = 0;
        return;
    }
    f32 phase = self->time / ((self->forward.rise + self->forward.fall) * 2.0f);
    Vec back = negate(self->model->forward);
    s128 offset = raw(scale(back, SpeedCurve_getDistance(forward, self->time)));
    if (self->reversed) {
        offset = raw(negate((Vec)offset));
        phase = 0.5f - phase;
    }
    phase *= self->height.rise + self->height.fall;
    Vec *position = &self->position;
    Vec up = UnitY();
    Vec moved = scale(up, SpeedCurve_getDistance(&self->height, phase));
    moved = plus((Vec)offset, moved);
    self->previous = self->position;
    s128 point = setW(raw(plus(self->start, moved)), 1.0f);
    self->position = (Vec)point;
    s128 step = raw(normalized(sub((Vec)point, self->previous)));
    s128 flat = setY(step, 0.0f);
    f32 length = root(getX(raw(products((Vec)flat))));
    Puppet_setUp(self->model, m2c_ee_vec4_bits(0.0f, length, -getY(step), 0.0f));
    Puppet_setPosition(self->model, position);
}
