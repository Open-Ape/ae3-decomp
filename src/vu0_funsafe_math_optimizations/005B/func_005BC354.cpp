/* matching device: -funsafe-math-optimizations selects the EE rsqrt.s for distance over square root. */
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and the identity basis. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant W unit vector. */
register Vec unit asm("vf0");

static inline Vec F(s128 q) { return (Vec)q; }

struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 a) { q = a; }
};

struct Rows { s128 x, y, z, w; };
struct Entry { Vec4 pos; s128 dir, scale; Rows matrix; };

/* Layout from the constructor func_005BBD04. Field roles are inferred. */
struct Self {
    u8 pad0[0x190];
    Entry first, second, third;
    f32 timer;
    void *items[3];
    f32 start, ratio, end;
    bool active;
    f32 time, elapsed, delay;
};

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    void set(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" s128 func_0044BD3C(f32, f32, f32, f32);

static inline Matrix Unit()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

/* Plain pointer that starts out empty. */
struct Link {
    Self *target;
    Link() { target = 0; }
    void set(Self *value) { target = value; }
};

struct Swing {
    f32 value;
    s128 from, to, current;
    Matrix matrix;
    Link owner;
    Swing()
    {
        value = 0.0f;
        from = to = current = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        matrix.set(Unit());
    }
};

struct State {
    Swing swing;
    bool enabled, active;
    f32 range, speed;
};
struct Actor {
    State *(**vt)(Actor *, s128);
    u8 pad4[0x2C];
    Vec4 position;
};
struct Table { f32 *(**vt)(Table *, s128); };

extern "C" {
extern const s128 D_00715AD0, D_00715AE0;
Actor *func_00221644();
void func_00371994(Swing *, f32, f32);
void func_0037A6DC(f32 *, f32);
s32 func_0037A8AC(Actor *);
Table *func_0037D348();
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec d = __builtin_mips5900_vsub(15, F(a.q), F(b.q), F(a.q));
    return Vec4((s128)d);
}

static inline f32 dot(const Vec4 &a, const Vec4 &b)
{
    Vec p = __builtin_mips5900_vmul(15, F(a.q), F(b.q), F(a.q));
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    p = __builtin_mips5900_vaddbc(15, p, p, 4, p);
    f32 f;
    /* matching device: read the low word of the sum as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(p));
    return f;
}

static inline f32 square(const Vec4 &v) { return dot(v, v); }

static inline Vec4 normal(const Vec4 &v)
{
    Vec d = __builtin_mips5900_vmul(15, F(v.q), F(v.q), F(v.q));
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, F(v.q), inv, d);
    return Vec4((s128)d);
}

struct Timer {
    f32 value;
    Timer(f32 v) { func_0037A6DC(&value, v); }
};

extern "C" void func_005BC354(Self *self, Actor *actor, s32, s32 message)
{
    if (func_0037A8AC(actor)) {
        if (message == 100 || message == 101)
            self->start = Timer(self->ratio).value;
        if (message == 101)
            self->delay = 0.0f;
        if (message == 102) {
            Actor *player = func_00221644();
            self->first.pos = player->position;
            self->first.scale = MakeVec4(10.0f, 10.0f, 10.0f, 1.0f);
            /* matching device: the span is written out twice, which keeps its registers apart. */
            const Vec4 n = normal(self->third.pos - self->second.pos);
            f32 distance = dot(self->first.pos - self->second.pos, n);
            self->timer = Timer(distance / __builtin_sqrtf(square(self->third.pos - self->second.pos))).value;
            Swing swing;
            swing.from = self->second.pos.q;
            swing.to = self->third.pos.q;
            swing.value = self->timer;
            func_00371994(&swing, self->timer, 3.14159274f);
            swing.owner.set(self);
            State *state = actor->vt[2](actor, D_00715AD0);
            if (state && !state->enabled) {
                state->swing = swing;
                state->active = true;
                if (func_0037D348()) {
                    Table *table = func_0037D348();
                    state->speed = *table->vt[2](table, D_00715AE0);
                }
            }
        }
    }
}
