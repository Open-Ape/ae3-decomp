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

/* Layout from the constructor func_005BBD04. Field roles are inferred. */
struct Self {
    u8 pad0[0x110];
    Entry base;
    void *owner;
    Entry first, second, third;
    f32 timer;
    void *items[3];
    f32 start, ratio, end;
    bool active;
    f32 time, elapsed, delay;
    void *child;
};

extern "C" {
extern f32 D_00635488;
Matrix *func_0037A1CC(Entry *);
void func_0037A6EC(f32 *, f32);
void func_0037A738(f32 *, f32);
void func_0037A75C(f32 *, f32, f32);
void func_005BD014(Self *);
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
    void advance(f32 delta) { func_0037A6EC(value, delta); }
    void clamp(f32 low, f32 high) { func_0037A75C(value, low, high); }
};

extern "C" void func_005BC89C(Self *self)
{
    Countdown start = { &self->start };
    f32 step = 1.0f;
    start.advance(D_00635488);
    start.clamp(0.0f, 10.0f);
    func_0037A738(&self->end, step);
    func_0037A738(&self->time, step);
    func_0037A738(&self->delay, step);
    Matrix m = *func_0037A1CC(&self->base);
    self->second.pos = m * MakeVec4(0.0f, -0.5f, 0.0f, 1.0f);
    self->third.pos = m * MakeVec4(0.0f, 0.5f, 0.0f, 1.0f);
    self->third.scale = self->second.scale = MakeVec4(10.0f, 10.0f, 10.0f, 1.0f);
    if (self->second.pos[1] > self->third.pos[1]) {
        Entry t = self->second;
        self->second = self->third;
        self->third = t;
    }
    if (self->child)
        func_005BD014(self);
}
