#include "game/entity/BarEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the matrix products. */
typedef float Vec __attribute__((vector_size(16)));

struct Vec4;
struct LaneRef {
    Vec4 *const v;
    const s32 i;
    LaneRef(Vec4 *v_, s32 i_) : v(v_), i(i_) {}
    operator f32() const;
};
struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 a) { q = a; }
    LaneRef operator[](s32 i) { return LaneRef(this, i); }
};
struct Rows { s128 x, y, z, w; };
struct Matrix { Vec4 x, y, z, w; };

struct Entry { Vec4 pos, dir, scale; Rows matrix; };

inline LaneRef::operator f32() const
{
    s128 t;
    f32 f;
    /* matching device: rotate the selected lane into the low word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v->q));
    /* matching device: read the low word as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" {
extern f32 game_pictureTime;
Matrix *EntityTransform_makeMatrix(Entry *);
void Timer_subtract(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
void BarEntity_updateCamera(BarEntity *);
}

static inline Vec F(s128 q) { return (Vec)q; }

static inline Vec4 operator*(const Matrix &m, const Vec4 &p)
{
    Vec t = __builtin_mips5900_vmulbc(15, F(m.x.q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.y.q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.z.q), F(p.q), 4, t);
    Vec o = __builtin_mips5900_vmaddbc(15, t, F(m.w.q), F(p.q), 8, o);
    return Vec4((s128)o);
}

static inline Vec4 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Vec4(m2c_ee_ppacw(zw, xy));
}

/* A timer reached through its address: count down, then clamp. */
struct Countdown {
    f32 *value;
    void advance(f32 delta) { Timer_subtract(value, delta); }
    void clamp(f32 low, f32 high) { Timer_clamp(value, low, high); }
};

extern "C" void BarEntity_update(BarEntity *self)
{
    Countdown start = { &self->blockTime };
    f32 step = 1.0f;
    start.advance(game_pictureTime);
    start.clamp(0.0f, 10.0f);
    Timer_advance(&self->f2F8, step);
    Timer_advance(&self->freeTime, step);
    Timer_advance(&self->f308, step);
    Matrix m = *EntityTransform_makeMatrix((Entry *)&self->transform);
    ((Entry &)self->lower).pos = m * MakeVec4(0.0f, -0.5f, 0.0f, 1.0f);
    ((Entry &)self->upper).pos = m * MakeVec4(0.0f, 0.5f, 0.0f, 1.0f);
    ((Entry &)self->upper).scale = ((Entry &)self->lower).scale = MakeVec4(10.0f, 10.0f, 10.0f, 1.0f);
    if (((Entry &)self->lower).pos[1] > ((Entry &)self->upper).pos[1]) {
        Entry t = ((Entry &)self->lower);
        ((Entry &)self->lower) = ((Entry &)self->upper);
        ((Entry &)self->upper) = t;
    }
    if (self->camera)
        BarEntity_updateCamera(self);
}
