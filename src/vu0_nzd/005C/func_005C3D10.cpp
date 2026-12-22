/* matching device: -mvu0-use-vf1-vf31 enables vector math and
 * -mno-check-zero-division preserves the unguarded frame remainder. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: reduce four equal lanes to a single flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 halves = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

/* Compares four lanes like equal; the zero test of the inverted mask stays a real comparison. */
static inline s64 equalFirst(s128 a, s128 b)
{
    u64 bits = (u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inverted;
    /* matching device: keep the inversion separate. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    s64 result = 0;
    if (inverted == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

/* Names occupy two quadwords. */
struct Name {
    s128 lo, hi;
};

/* Layout inferred from the object constructor and the two point updates. */
struct Point {
    Vec position;
    s128 velocity;
    Vec data;
};
struct Model { u8 pad[0x30]; u8 visible; };
struct Effect {
    u8 pad0[0x30];
    Name key;
    s32 hidden;
    u8 pad54[4];
    f32 duration;
    s32 index;
    Point points[2];
    Model *model;
    s32 frame;
    s32 blink;
    u8 padCC[4];
    s32 onTime;
    u8 padD4[4];
    s32 period;
    u8 started;
};

/* matching device: the constant VU register provides the homogeneous origin. */
register Vec unit asm("vf0");

extern "C" void func_00441F40(void *);

struct Matrix;
/* Plain rows keep matrix and name temporaries in separate stack slots. */
struct Matrix { s128 x, y, z, w; };

extern "C" {
extern const Name D_00716640, D_00716660, D_00716680;
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
f32 func_004748AC(s128, s128);
s128 func_0044C3C8(s128, f32);
void func_00168838(f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00267F8C(Model *, const Matrix *);
s32 func_0037A7AC();
void func_003794F8(Vec, s128, f32);
}

static inline bool named(const Effect *e, const Name &n) { return equalFirst(e->key.lo, n.lo) && equal(e->key.hi, n.hi); }

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix out;
    func_00441F40(&out);
    func_00441F70(&out, &a, &b);
    return out;
}

static inline Matrix Same(const Matrix &m) { Matrix out; out.x = m.x; out.y = m.y; out.z = m.z; out.w = m.w; return out; }

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    m2c_ee_v2di zero = (m2c_ee_v2di)(s128)0;
    m2c_ee_v2di w = __builtin_mips5900_pcpyud(zero, (m2c_ee_v2di)m2c_ee_prot3w((s128)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(w, zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Same(m);
}

static inline Matrix Translate(Vec t)
{
    Matrix m;
    func_00441F40(&m);
    /* matching device: the two masked moves replace XYZ and W in sequence. */
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m2c_ee_v2di zero = (m2c_ee_v2di)(s128)0;
    m2c_ee_v2di high = __builtin_mips5900_pcpyud(zero, (m2c_ee_v2di)m2c_ee_prot3w((s128)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(high, zero);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Same(m);
}

static inline Matrix Scale(s128 value)
{
    Matrix m;
    func_00441F40(&m);
    Vec v = (Vec)value;
    m.x = (s128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (s128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (s128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (s128)unit;
    return Same(m);
}

static inline Matrix Turn(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, q);
}

static inline Vec midpoint(Effect *e)
{
    Vec a = e->points[0].position;
    Vec b = e->points[1].position;
    Vec v = __builtin_mips5900_vadd(15, a, b, a);
    return __builtin_mips5900_vmulf(15, v, 0.5f, v);
}

static inline Vec direction(Effect *e)
{
    Vec a = e->points[0].position;
    Vec b = e->points[1].position;

    Vec v = __builtin_mips5900_vsub(15, b, a, b);
    Vec d = __builtin_mips5900_vmul(15, v, v, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, q, d);
    return d;
}

static inline f32 Root(f32 x, Vec ready)
{
    f32 r;
    /* matching device: issue the delayed EE square root after the cross product. */
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x), "j"(ready));
    return r;
}

static inline s128 rotation(Effect *self)
{
    f32 one = 1.0f;
    /* matching device: the up vector repeats the same word pair. */
    f32 zero = 0.0f;
    s128 pair = m2c_ee_ppacw_bits(one, zero);
    s128 up = m2c_ee_ppacw(pair, m2c_ee_ppacw_bits(one, 0.0f));
    Vec dir = direction(self);
    f32 dot = func_004748AC(up, (s128)dir) + one;
    Vec a = (Vec)up;
    Vec acc = __builtin_mips5900_vopmula(a, dir);
    f32 doubled = dot + dot;
    /* matching device: constrain the scalar and VU inputs together. */
    asm("" : "+j"(a) : "f"(doubled));
    Vec cross = __builtin_mips5900_vopmsub(acc, dir, a);
    f32 len = Root(doubled, cross);
    Vec axis = __builtin_mips5900_vmulf(15, cross, one / len, cross);
    return func_0044C3C8((s128)axis, len * 0.5f);
}

static inline s128 Q(Vec v) { return (s128)v; }
static inline Vec Times(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline s128 spin(Vec axis, f32 angle)
{
    Vec product = Times(axis, func_0036DA14(angle));
    /* matching device: keep the axis live so the product takes the factor's register. */
    asm("" : "=j"(product) : "0"(product), "j"(axis));
    s128 scaled = Q(product);
    return func_0044C3C8(scaled, func_0036DBF4(angle));
}

static inline Vec origin(const Matrix &m)
{
    Vec acc = __builtin_mips5900_vmulbc(15, (Vec)m.x, unit, 1, (Vec)m.x);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.y, unit, 2, (Vec)m.y);
    acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)m.z, unit, 4, (Vec)m.z);
    return __builtin_mips5900_vmaddbc(15, acc, (Vec)m.w, unit, 8, (Vec)m.w);
}

extern "C" void func_005C3D10(Effect *self)
{
    Matrix world;
    func_00441F40(&world);
    if (!self->model)
        return;

    s128 q = rotation(self);
    Matrix orientation;
    func_00441F40(&orientation);
    Matrix offset = Identity();
    Name key;
    key = D_00716640;
    if (named(self, key))
        orientation = Identity();
    else
        orientation = Turn(q);

    /* matching device: pack the small vertical offset. */
    key = D_00716660;
    if (named(self, key))
        offset = Translate((Vec)m2c_ee_vec4_bits(0, 1.4f, 0, 0));
    /* matching device: pack uniform scale with a unit W lane. */
    world = Translate(midpoint(self)) * orientation * Scale(m2c_ee_vec4_bits(0.7f, 0.7f, 0.7f, 1.0f));

    key = D_00716680;
    if (named(self, key)) {
        if (!self->started) {
            self->started = 1;
            /* matching device: load the first argument after the store. */
            asm("" : "+m"(self->started) : : "$f12");
            func_00168838(0.5f, 0.7f);
        }
        f32 angle = 1.57079637f;
        /* matching device: pack the elevation and rotation axis. */
        world = Translate(midpoint(self)) * Translate((Vec)m2c_ee_vec4_bits(0, 10.0f, 0, 1))
              * Turn(spin((Vec)m2c_ee_vec4_bits(0, 0, 1, 0), angle));
        if (self->hidden)
            self->model->visible = 0;
    }

    Matrix result = offset * world;
    func_00267F8C(self->model, &result);
    if (self->blink)
        self->model->visible = self->frame % self->period < self->onTime;
    if (func_0037A7AC()) {
        /* matching device: pack the debug marker color. */
        s128 color = m2c_ee_vec4_bits(0, 1, 0, 1);
        func_003794F8(origin(world), color, 10.0f);
    }
}
