/* Draws a textured box of particles that sways in the wind and wraps around the camera inside a pair of bounds: sends
   the combined matrix, the clamped origin, the scroll offsets and the animation constants to the vector unit in four
   passes.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
}
struct Matrix {
    Vec row[4];
    Matrix() { func_00441F40(this); }
};
struct Rows { s128 row[4]; };

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}
static inline Matrix inverse(const Matrix &a)
{
    Matrix r;
    func_00359F44(&r, &a);
    return r;
}

struct Key;
struct Name { u128 lo, hi; };
struct Context;
struct Camera;
extern "C" {
void func_003AFC08(Key *);
s32 func_003B7A00(Context *, const Key *);
s32 func_003B76D0(Context *, s32);
u8 *func_003B7740(Context *, f32);
/* matching device: the packet end is passed here; the definition takes only the context. */
void func_003B7798(Context *, u8 *);
Camera *func_003B7738(Context *);
const Matrix *func_003BAF48(Camera *);
const Matrix *func_003BAF58(Camera *);
const Matrix *func_003BAF68(Camera *);
/* matching device: the last value is passed as 64 bits here; the definition takes 32. */
u8 *func_003AFE58(u8 *, u64, u64);
/* matching device: the address is passed as 32 bits here; the definition takes 64. */
u8 *func_003AFD98(u8 *, s32, s32, s32, u32, s64);
u8 *func_003B3B40(u8 *);
s32 *func_0028A31C(void);
s32 func_0028A53C(s32 *, const Name *);
s32 func_003AFB68(s32, s32);
u8 *func_003AFE00(u8 *, s32);
f32 func_002542DC(Camera *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u128 func_0044BD80(u128, s32, f32);
extern const Name D_006EDE90;
extern Camera *D_0064943C;
/* The address loads in the packet refer to address zero. */
extern u8 D_0[];
extern u8 D_00628260[];
}
struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
    Key() { func_003AFC08(this); }
};

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, m.row[0], p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, m.row[1], p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, m.row[2], p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, m.row[3], p, 8, v);
}
static inline Vec mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }
static inline Vec integral(Vec a)
{
    Vec i = __builtin_mips5900_vftoi0(15, a, a);
    Vec r; /* every lane is written by the conversion */
    return __builtin_mips5900_vitof0(15, i, r);
}
/* Packs the ZW pair before the XY pair. */
static inline s128 bits(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_vec4_bits(x, y, z, w); }
/* matching device: the same vector with the XY pair packed first. */
static inline s128 bitsXYFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 X(s128 v) { return low(v); }
static inline f32 Y(s128 v) { return low((s128)__builtin_mips5900_prot3w((v4si)v)); }
static inline f32 Z(s128 v) { return low((s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0)); }
static inline Vec vmin(Vec a, Vec b) { return __builtin_mips5900_vmini(15, a, b, a); }
static inline Vec vmax(Vec a, Vec b) { return __builtin_mips5900_vmax(15, a, b, a); }

/* The resource found for a name; the key points at it. */
struct Id {
    s32 v;
    Id(const Name &n) : v(func_0028A53C(func_0028A31C(), &n)) {}
};

/* Lane i of v replaced by a value. */
static inline u128 withLane(u128 v, s32 i, f32 value)
{
    u128 mask = 0xFFFFFFFF;
    v2di word;
    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and mask into the same lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
    v2di keep = __builtin_mips5900_pnor((v2di)mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, keep), word);
}

/* A lane reference: the source writes v[i] and stores it as a float. */
struct Vec4;
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 value) const;
    void set(f32 value) const;
};
struct Vec4 {
    u128 q;
    Vec4(s128 v) : q((u128)v) {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};
inline void ElemRef::operator=(f32 value) const { p->q = withLane(p->q, i, value); }
/* matching device: the second store goes through the out-of-line copy of the setter. */
inline void ElemRef::set(f32 value) const { p->q = func_0044BD80(p->q, i, value); }

extern "C" void func_00281C10(Context *ctx, s128 span, s32 count, s128 delta, s128 rate, s128 upper, s128 lower, f32 phase)
{
    Camera *cam = func_003B7738(ctx);
    const Matrix *a = func_003BAF48(cam);
    const Matrix *b = func_003BAF58(cam);
    const Matrix *c = func_003BAF68(cam);
    Matrix combined = *b * *a;
    Matrix view = inverse(*a);
    f32 z = Z(span);
    f32 half = z * 0.5f;
    Vec point = (Vec)bits(0, 0, half, 1);
    point = transform(view, point);
    Vec o = sub(point, scale((Vec)span, 0.5f));
    o = vmin(sub((Vec)upper, (Vec)span), o);
    o = vmax((Vec)lower, o);
    /* The values kept across the calls are 128-bit integers, so they stay in general registers. */
    s128 origin = (s128)o;
    Vec inv = (Vec)bits(1.0f / X(span), 1.0f / Y(span), 1.0f / z, 0);
    Vec cell = mul(integral(mul(o, inv)), (Vec)span);
    Vec one = (Vec)bitsXYFirst(1, 1, 1, 0);
    Vec wrapped = add(one, mul(sub(cell, o), inv));
    s128 base = (s128)wrapped;

    Key key;
    Name name = D_006EDE90;
    Id id(name);
    key.sort = 100000.0f;
    key.data = &id.v;
    key.count = 1;
    s32 entry = func_003B7A00(ctx, &key);
    func_003B76D0(ctx, entry);
    u8 *p = func_003B7740(ctx, 0);
    p = func_003AFE00(p, func_003AFB68(entry, 0));
    p = func_003AFE58(p, 0x42, 0x8000000044ULL);
    p = func_003AFE58(p, 0x47, 0x51001);
    p = func_003AFD98(p, 0, 0x50, (s32)D_00628260, 0, 0);
    f32 step = func_002542DC(D_0064943C);
    Vec movement = scale((Vec)rate, step);
    s128 scaled = (s128)movement;
    for (s32 i = 0; i < 4; i++) {
        Vec4 wind(bits(0, 0, 0, 0));
        f32 angle = phase + i * 1.2f;
        wind[0] = func_0036DA14(angle) * 0.005f;
        wind[2].set(func_0036DBF4(angle) * 0.005f);
        p = func_003AFD98(p, 19, 0x10, 0, 0, 0x6C128000);
        f32 t = i * 0.2f;
        *(Rows *)p = *(Rows *)&combined;
        p += 0x40;
        *(Rows *)p = *(Rows *)c;
        p += 0x40;
        *(s128 *)p = origin;
        p += 16;
        *(s128 *)p = span;
        p += 16;
        *(Vec *)p = add(add(add((Vec)base, (Vec)delta), (Vec)wind.q), (Vec)bits(1, 1, 1, 0));
        p += 16;
        *(s32 *)p = count / 4;
        p += 16;
        *(s128 *)p = bits(t + 0.123f, t + 0.456f, 0.789f - t, 0);
        p += 16;
        *(s128 *)p = bits(0, 0, 0, 0);
        p += 16;
        *(s128 *)p = bits(1, 1, 0, 0);
        p += 16;
        *(s128 *)p = scaled;
        p += 16;
        ((s32 *)p)[0] = 255;
        ((s32 *)p)[1] = 255;
        ((s32 *)p)[2] = 255;
        ((s32 *)p)[3] = 128;
        p += 16;
        ((u64 *)p)[0] = 0x502B400000008001ULL;
        ((u64 *)p)[1] = 0x52521;
        p += 16;
        ((u64 *)p)[0] = 0;
        ((u32 *)p)[2] = 0x11000000;
        ((u32 *)p)[3] = 0x14000000 | ((u32)D_0 / 8);
        p += 16;
    }
    func_003B7798(ctx, func_003B3B40(p));
}
