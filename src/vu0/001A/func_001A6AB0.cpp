/* Moves a carried object along its arc, once out and once back, and turns it to its direction of travel. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Model {
    u8 pad0[0x40];
    s128 position;
    Vec forward;
};

/* matching device: the direction passes through its own stack slot on the way to the call. */
struct Direction {
    u128 q;
    Direction(u128 v) { q = v; }
    u128 get() const { return q; }
};

/* Inferred from this update and from the code that starts the arc. */
struct Curve {
    u8 pad0[0xC];
    f32 rise, fall;
};
struct Carried {
    void *unused;
    Model *model;
    u8 pad8[8];
    s128 start, position, previous;
    Curve forward, height;
    f32 distance, lift;
    bool returning;
    u8 pad71[3];
    f32 time, delay;
};

extern "C" {
extern f32 D_00635488, D_0063F3D8, D_0063F3E0, D_0063F3E4;
extern u8 D_00734110[];
f32 func_00185DBC(const Curve *, f32);
void func_00185D24(Curve *, f32, f32, f32);
s32 func_0018B5E8(void *, s32);
void func_00276F68(Model *, void *, s32, s32);
void func_0027655C(Model *, u128);
void func_00276234(Model *, const s128 *);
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

/* 1 when any word differs. */
static inline s32 differs(s128 a, s128 b)
{
    s128 equal = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: test all packed lanes at once and return 0 or 1. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(result) : "r"(equal));
    return result;
}

extern "C" s32 func_001A6AB0(Carried *self, void *task)
{
    Curve *forward = &self->forward;
    self->time += D_00635488;
    if (self->forward.rise + self->forward.fall <= self->time) {
        func_00276F68(self->model, D_00734110, 0, 0);
        if (self->returning) {
            func_0018B5E8(task, 2);
            return 0;
        }
        s128 start = self->start;
        s128 now = self->model->position;
        f32 y = getY(start);
        s128 point = setY(now, y + (y - getY(now)));
        self->start = point;
        s128 placed = setW(point, 1.0f);
        self->position = placed;
        self->previous = placed;
        self->returning = true;
        self->time = 0.0f;
        self->delay = D_0063F3D8;
        func_00185D24(forward, self->distance * 3.0f, 400.0f, 400.0f);
        func_00185D24(&self->height, self->lift * 4.0f, D_0063F3E0, D_0063F3E4);
    }
    f32 phase = self->time / ((self->forward.rise + self->forward.fall) * 2.0f);
    Vec back = negate(self->model->forward);
    s128 offset = raw(scale(back, func_00185DBC(forward, self->time)));
    if (self->returning) {
        offset = raw(negate((Vec)offset));
        phase = 0.5f - phase;
    }
    phase *= self->height.rise + self->height.fall;
    Vec up = UnitY();
    Vec moved = scale(up, func_00185DBC(&self->height, phase));
    moved = plus((Vec)offset, moved);
    s128 next = raw(plus((Vec)self->start, moved));
    self->delay -= D_00635488;
    bool expired = self->delay <= 0.0f;
    if (expired)
        self->previous = self->position;
    s128 point = setW(next, 1.0f);
    self->position = point;
    if (self->delay <= 0.0f) {
        s128 previous = self->previous;
        self->delay += D_0063F3D8;
        if (differs(point, previous)) {
            s128 step = raw(normalized(sub((Vec)point, (Vec)previous)));
            s128 flat = setY(step, 0.0f);
            f32 length = __builtin_sqrtf(getX(raw(products((Vec)flat))));
            if (length > 1e-6f) {
                Direction direction(m2c_ee_vec4_bits(0.0f, length, self->returning ? -getY(step) : getY(step), 0.0f));
                func_0027655C(self->model, direction.get());
            }
        }
    }
    func_00276234(self->model, &self->position);
    return 0;
}
