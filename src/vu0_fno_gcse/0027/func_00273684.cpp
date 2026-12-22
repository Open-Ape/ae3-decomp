/* Draws up to four full-width screen strips at depths spread across a volume, blending one more layer per strip.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations and -fno-gcse keeps the packet constants
   in the loop. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}
struct Vec4;
/* Reads one lane of a vector. */
struct ElemRef {
    const Vec4 *const p;
    const s32 i;
    ElemRef(const Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    f32 get() const;
};
struct Vec4 {
    Vec v;
    Vec4() {}
    Vec4(Vec a) : v(a) {}
    ElemRef operator[](s32 i) const { return ElemRef(this, i); }
};
struct Matrix {
    Vec row[4];
    ElemRef lane(s32 r, s32 i) const { return ElemRef((const Vec4 *)&row[r], i); }
    Matrix() { func_00441F40(this); }
};
static inline f32 low(u128 v)
{
    f32 f;
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 lane(u128 v, s32 i)
{
    u128 t;
    /* matching device: wait for the load and shift the selected lane to the low word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    return low(t);
}
inline f32 ElemRef::get() const { return lane((u128)p->v, i); }

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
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
const Matrix *func_003BAF58(Camera *);
const Matrix *func_003BAF68(Camera *);
/* matching device: the last value is passed as 64 bits here; the definition takes 32. */
u8 *func_003AFE58(u8 *, u64, u64);
u8 *func_003B0A48(u8 *, u64, u64, u64);
s32 *func_0028A31C(void);
s32 func_0028A508(s32 *, const char *);
s32 func_002538E8(void);
u8 *func_002EAA3C(u8 *);
/* matching device: the test word is passed as 32 bits here; the definition takes 64. */
u8 *func_002EAADC(u8 *, u64, u32, s32);
u8 *func_002EAC9C(u8 *, u64, u32, s32, s32, s64, u64);
extern const char D_006ED740[];
extern Camera **D_0064943C;
extern s32 D_00649DC4;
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
static inline s128 bits(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_vec4_bits(x, y, z, w); }

static inline f32 magnitude(f32 v)
{
    f32 r;
    /* matching device: written out, the instruction is scheduled later than the builtin. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

/* A packed screen position: 12.4 fixed point X and Y with a 32-bit depth. */
static inline u64 coord(u64 x, u64 y, s64 z)
{
    u64 v = (u64)z << 32;
    v |= y << 20;
    v |= x;
    return v;
}

extern "C" void func_00273684(Context *ctx, const Matrix *data, u64 color)
{
    color >>= 24;
    Key key;
    s32 id = func_0028A508(func_0028A31C(), D_006ED740);
    u32 width = func_002538E8();
    key.data = &id;
    key.count = 1;
    key.sort = 100000.0f;
    func_003B76D0(ctx, func_003B7A00(ctx, &key));
    u8 *p = func_003B7740(ctx, 0);
    Camera *cam = D_0064943C[1];
    u64 half = (u64)D_00649DC4 / 2;
    const Matrix *b = func_003BAF58(cam);
    const Matrix *c = func_003BAF68(cam);
    Matrix product = *c * *b;
    p = func_003AFE58(p, 0x42, 0x64);
    p = func_003AFE58(p, 0x47, 0x31001);
    p = func_003B0A48(p, coord(0x7000, 0x800 - half, 0), coord(0x9000, 0x800 + half, 0), 0x80808080ULL);
    f32 center = data->lane(3, 2).get();
    f32 extent = data->lane(2, 2).get();
    center = magnitude(center);
    extent = magnitude(extent);
    s32 alpha = (255 - color) >> 1;
    for (s32 i = 0; i < 4; i++) {
        f32 distance = (center + extent * 0.5f) - (extent * i) * 0.3333333f;
        if (distance < 0)
            continue;
        Vec4 position = transform(product, (Vec)bits(0, 0, distance, 1));
        s64 depth = (s32)(position[2].get() / position[3].get() * 16.0f);
        p = func_003AFE58(p, 0x42, 0x64);
        p = func_003AFE58(p, 0x47, 0x51001);
        u64 z = (u64)depth << 32;
        u64 lo = z | ((0x800 - half) << 20) | 0x7000;
        u64 hi = z | ((0x800 + half) << 20) | 0x9000;
        p = func_003B0A48(p, lo, hi, 0x808080);
        p = func_002EAA3C(p);
        for (s32 j = 0; j <= i; j++)
            p = func_002EAADC(p, width, 0x31001, j);
        p = func_002EAC9C(p, width, 0x33001, i, alpha, 0, 0x44);
    }
    func_003B7798(ctx, p);
}
