/* Draws a box of particles that wraps around the camera: sends the combined matrix, the wrapped origin and the
   animation constants to the vector unit in four passes, each a quarter of the particle count.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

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
extern u8 D_00628260[];
extern u8 D_4A0[];
}
struct Key {
    f32 sort;
    s32 data;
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

/* One packet quadword. */
union Quad { s128 q; s32 w[4]; };

extern "C" void func_002821D4(Context *ctx, s32 span, s32 count, s128 delta, s128 color)
{
    Camera *cam = func_003B7738(ctx);
    const Matrix *a = func_003BAF48(cam);
    const Matrix *b = func_003BAF58(cam);
    const Matrix *c = func_003BAF68(cam);
    Matrix combined = *b * *a;
    Matrix view = inverse(*a);
    f32 size = span;
    f32 half = size * 0.5f;
    Vec one = (Vec)bitsXYFirst(1, 1, 1, 0);
    Vec corner = scale(one, half);
    Vec point = (Vec)bits(0, 0, half, 1);
    point = transform(view, point);
    f32 inv = 1.0f / size;
    Vec origin = sub(point, corner);
    /* The values kept across the calls are 128-bit integers, so they stay in general registers. */
    s128 start = (s128)origin;
    Vec cell = scale(integral(scale(origin, inv)), size);
    Vec offset = scale(sub(cell, origin), inv);
    Vec wrapped = add(one, offset);
    s128 base = (s128)wrapped;

    Key key;
    key.sort = 100000.0f;
    key.data = 0;
    key.count = 0;
    func_003B76D0(ctx, func_003B7A00(ctx, &key));
    u8 *p = func_003B7740(ctx, 0);
    p = func_003AFE58(p, 0x42, 0x8000000044ULL);
    p = func_003AFE58(p, 0x47, 0x51000);
    p = func_003AFD98(p, 0, 0x50, (s32)D_00628260, 0, 0);
    for (s32 i = 0; i < 4; i++) {
        p = func_003AFD98(p, 18, 0x10, 0, 0, 0x6C118000);
        f32 t = i * 0.2f;
        *(Rows *)p = *(Rows *)&combined;
        p += 0x40;
        *(Rows *)p = *(Rows *)c;
        p += 0x40;
        *(s128 *)p = start; p += 16;
        *(s128 *)p = bits(300, 300, 300, 0); p += 16;
        *(Vec *)p = add(add((Vec)base, (Vec)delta), (Vec)bits(1, 1, 1, 0)); p += 16;
        *(s32 *)p = count / 4; p += 16;
        *(s128 *)p = bits(t + 0.123f, t + 0.456f, 0.789f - t, 0); p += 16;
        ((s32 *)p)[0] = 176; ((s32 *)p)[1] = 176; ((s32 *)p)[2] = 176;
        ((s32 *)p)[3] = 0; p += 16;
        ((Quad *)p)->w[0] = 176; ((Quad *)p)->w[1] = 176; ((Quad *)p)->w[2] = 176;
        ((Quad *)p)->w[3] = 16; p += 16;
        *(s128 *)p = color;
        p += 16;
        ((u64 *)p)[0] = 0x4064C00000008001ULL;
        ((u64 *)p)[1] = 0x5151; p += 16;
        ((u64 *)p)[0] = 0;
        ((u32 *)p)[2] = 0;
        ((u32 *)p)[3] = 0x14000000 | ((u32)D_4A0 >> 3);
        p += 16;
    }
    func_003B7798(ctx, func_003B3B40(p));
}
