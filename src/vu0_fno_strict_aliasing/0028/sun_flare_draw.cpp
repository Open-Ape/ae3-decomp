/* Draws a lens flare for a light direction: projects the light, measures how much of its disc is visible by shrinking
   that part of the depth test into one pixel, then draws ten sprites along the line through the screen centre.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations, and -fno-strict-aliasing keeps the packet stores
   behind the reload of the context pointer. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 holds (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (Vec)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4;
/* A reference to one lane of a vector. The index is not const: that decides the order of the two stores. */
struct Lane {
    Vec4 *const p;
    s32 i;
    Lane(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};
struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(Vec v) : q((s128)v) {}
    Lane operator[](s32 i) { return Lane(this, i); }
};
inline Lane::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: wait for the shift register and rotate the lane down. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"((u128)p->q));
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* The same storage kept as a float vector. */
struct Point {
    Vec q;
    Point() {}
    Point(Vec v) : q(v) {}
};

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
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

struct Key;
struct Name { u128 lo, hi; };
struct Context;
struct Camera {
    u8 pad0[0x2E0];
    Rows clip;
};
struct Sprite {
    Name name;
    u32 color, size;
    f32 scale, weight;
};
/* Three address and data pairs for the GS. */
struct Registers { u64 data[6]; };

extern "C" {
void func_003AFC08(Key *);
s32 func_003B7A00(Context *, const Key *);
s32 func_003B76D0(Context *, s32);
u64 *func_003B7740(Context *, f32);
/* matching device: the packet end is passed here; the definition takes only the context. */
void func_003B7798(Context *, u64 *);
Camera *func_003B7738(Context *);
const Matrix *func_003BAF48(Camera *);
const Matrix *func_003BAF58(Camera *);
const Matrix *func_003BAF68(Camera *);
const Matrix *func_003BAF78(Camera *);
void *memcpy(void *, const void *, u32);
s64 func_00283F24(void);
s64 func_00283F34(void);
u64 *func_00283F54(u64 *);
u64 *func_003AFDD8(u64 *, s32, s32, s32);
/* matching device: the last value is passed as 64 bits here; the definition takes 32. */
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B0A48(u64 *, u64, u64, u64);
u64 *func_003B0AA8(u64 *, u64, u64, u64, u64, u64);
/* matching device: the address is passed as 32 bits here; the definition takes 64. */
u64 *func_003AFD98(u64 *, s32, s32, s32, u32, s64);
s32 *func_0028A31C(void);
s32 func_0028A53C(s32 *, const Name *);
s32 func_003AFB68(s32, s32);
u64 *func_003AFE00(u64 *, s32);
extern s32 D_00649DC4, D_00649DC8;
extern Sprite D_0073F950[];
}
struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
    Key() { func_003AFC08(this); }
};

static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec mul(Vec a, Vec b)
{
    Vec r; /* every lane is written */
    return __builtin_mips5900_vmul(15, a, b, r);
}
static inline Vec add(Vec a, Vec b)
{
    Vec r; /* every lane is written */
    return __builtin_mips5900_vadd(15, a, b, r);
}
static inline Vec sub(Vec a, Vec b)
{
    Vec r; /* every lane is written */
    return __builtin_mips5900_vsub(15, a, b, r);
}
static inline Vec scale(Vec a, f32 b)
{
    Vec r; /* every lane is written */
    return __builtin_mips5900_vmulf(15, a, b, r);
}
static inline Vec vmin(Vec a, Vec b)
{
    Vec r; /* every lane is written */
    return __builtin_mips5900_vmini(15, a, b, r);
}
static inline Vec vmax(Vec a, Vec b)
{
    Vec r; /* every lane is written */
    return __builtin_mips5900_vmax(15, a, b, r);
}
static inline Vec toFixed(Vec v) { return (Vec)__builtin_mips5900_vftoi4(15, v, v); }
static inline Vec toFloat(Vec v)
{
    Vec r; /* every lane is written by the conversion */
    return __builtin_mips5900_vitof4(15, v, r);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, m.row[0], p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, m.row[1], p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, m.row[2], p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, m.row[3], p, 8, v);
}
/* The same with W taken as one. */
static inline Vec project(const Matrix &m, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, m.row[0], p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, m.row[1], p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, m.row[2], p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, m.row[3], unit, 8, v);
}
static inline Vec normalize(s128 v)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, (Vec)v, inv, d);
    return d;
}

static inline s32 low(s128 v)
{
    s32 n;
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(n) : "r"(v));
    return n;
}
static inline f32 lowf(s128 v)
{
    f32 f;
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline s128 rotate(s128 v) { return (s128)__builtin_mips5900_prot3w((v4si)v); }
static inline s32 X(s128 v) { return low(v); }
static inline s32 Y(s128 v) { return low(rotate(v)); }
static inline f32 XF(s128 v) { return lowf(v); }
static inline f32 YF(s128 v) { return lowf(rotate(v)); }

static inline bool less(f32 a, f32 b) { return a < b; }
static inline bool anyBelow(Vec4 &v, f32 limit)
{
    if (v[0] < limit || v[1] < limit || v[2] < limit || v[3] < limit)
        return true;
    return false;
}
static inline f32 smallest(Vec4 &v)
{
    f32 m = v[0];
    if (less(v[1], m))
        m = v[1];
    if (less(v[2], m))
        m = v[2];
    if (less(v[3], m))
        m = v[3];
    return m;
}

/* The same operations on whole vector objects. */
static inline Vec4 Of(f32 x, f32 y, f32 z, f32 w) { return Vec4(Pack(x, y, z, w)); }
static inline Vec4 mul4(Vec4 a, Vec4 b) { return Vec4(mul((Vec)a.q, (Vec)b.q)); }
static inline Vec4 add4(Vec4 a, Vec4 b) { return Vec4(add((Vec)a.q, (Vec)b.q)); }
static inline Vec4 sub4(Vec4 a, Vec4 b) { return Vec4(sub((Vec)a.q, (Vec)b.q)); }
static inline Vec4 min4(Vec4 a, Vec4 b) { return Vec4(vmin((Vec)a.q, (Vec)b.q)); }
static inline Vec4 max4(Vec4 a, Vec4 b) { return Vec4(vmax((Vec)a.q, (Vec)b.q)); }
static inline Vec4 fixed4(Vec4 a) { return Vec4(toFixed((Vec)a.q)); }
static inline Vec4 float4(Vec4 a) { return Vec4(toFloat((Vec)a.q)); }
static inline u64 *send(u64 *p, const Registers &regs)
{
    p = func_003AFDD8(p, 4, 0x10, 0);
    p[0] = (1ULL << 60) | 0x8003;
    p[1] = 0xE;
    p += 2;
    memcpy(p, &regs, sizeof(regs));
    p += 6;
    return p;
}
static inline u64 scissor(u64 x, u64 y) { return (x << 16) | (y << 48); }
static inline u64 *sendTarget(u64 *p, Registers &r, u64 frame)
{
    r.data[0] = frame;
    r.data[1] = 0x4C;
    r.data[3] = 0x40;
    r.data[2] = scissor(127, 127);
    r.data[5] = 0x18;
    r.data[4] = 0x7C0000007C00ULL;
    return send(p, r);
}
static inline u64 exponent(u64 size)
{
    u64 bits = 1;
    while ((1ULL << bits) < size)
        ++bits;
    return bits;
}
static inline u64 *sendTexture(u64 *p, Registers &r, u64 base, u64 width, u64 height)
{
    r.data[1] = 6;
    u64 word = (base << 5) | (1ULL << 34);
    word |= exponent(width) << 26;
    /* matching device: an empty statement that keeps the mask of the first size in front of the second count. */
    asm("" : "=m"(r.data[0]));
    r.data[0] = word | ((width << 8) | (exponent(height) << 30));
    r.data[3] = 0x14;
    r.data[2] = 0x60;
    r.data[5] = 8;
    r.data[4] = (height << 34) | (width << 14) | 0xA;
    return send(p, r);
}
static inline s64 corner(s32 x, s64 y, u64 z) { return (y << 16) | x | z; }
static inline u64 *sendArea(u64 *p, Vec4 *box, u64 z, u64 color)
{
    s64 from = corner(X(box[0].q) - 64, (s64)Y(box[0].q) - 64, z);
    s64 to = corner(X(box[1].q) + 64, (s64)Y(box[1].q) + 64, z);
    return func_003B0A48(p, from, to, color);
}
static inline u64 corner(u64 x, u64 y) { return (y << 16) | x | (-1ULL << 32); }
static inline u64 place(u64 x, s64 y) { return y | x; }
static inline s32 texel(s32 x, s32 y) { return (y << 16) | x; }

extern "C" void func_002825C8(Context *ctx, s128 direction)
{
    Camera *cam = func_003B7738(ctx);
    const Matrix *world = func_003BAF78(cam);
    const Matrix *a = func_003BAF48(cam);
    const Matrix *b = func_003BAF58(cam);
    const Matrix *screen = func_003BAF68(cam);
    s128 origin = *(s128 *)&world->row[3];
    Vec ray = scale(normalize(direction), 1000.0f);
    ray = __builtin_mips5900_vadd(15, (Vec)origin, ray, ray);
    s128 light = (s128)ray;
    Rows clip = cam->clip;
    Matrix combined = *b * *a;
    Vec4 planes = project(*(Matrix *)&clip, (Vec)light);
    if (anyBelow(planes, -50.0f))
        return;
    f32 nearest = smallest(planes);
    f32 fade = 1.0f;
    Vec divided; /* W is not used */
    Vec point = project(combined, (Vec)light);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, 8, point, 8));
    divided = __builtin_mips5900_vmulf(7, point, inv, divided);
    Vec4 centre = project(*screen, divided);
    Vec4 box[2];
    box[0] = toFixed(sub((Vec)centre.q, Pack(8.0f, 8.0f, 0.0f, 0.0f)));
    box[1] = toFixed(add((Vec)centre.q, Pack(8.0f, 8.0f, 0.0f, 0.0f)));
    u64 *p;
    {
        Key key;
        key.sort = 10000.0f;
        key.data = 0;
        key.count = 0;
        func_003B76D0(ctx, func_003B7A00(ctx, &key));
        p = func_003B7740(ctx, 0.0f);
    }
    p = func_003AFE58(p, 0x42, 0x68);
    p = func_003AFE58(p, 0x47, 0x31001);
    p = sendArea(p, box, -1ULL << 32, 0);
    p = func_003AFE58(p, 0x42, 0x68);
    p = func_003AFE58(p, 0x47, 0x51001);
    p = sendArea(p, box, 0, 0x80000000ULL);

    Registers target, source;
    p = sendTexture(sendTarget(p, target, func_00283F34() | 0x20000), source, func_00283F24(), 512, D_00649DC4);
    p = func_003AFE58(p, 0x3F, 0);

    Vec4 area[2];
    area[0] = max4(mul4(sub4(float4(box[0]), Vec4(Pack(1792.0f, 2048.0f - D_00649DC4 * 0.5f, 0.0f, 0.0f))), Of(1.0f, 1.0f, 0.0f, 0.0f)), Of(0.0f, 0.0f, 0.0f, 0.0f));
    area[1] = max4(mul4(sub4(float4(box[1]), Vec4(Pack(1792.0f, 2048.0f - D_00649DC4 * 0.5f, 0.0f, 0.0f))), Of(1.0f, 1.0f, 0.0f, 0.0f)), Of(0.0f, 0.0f, 0.0f, 0.0f));
    area[0] = min4(area[0], Of(512.0f, D_00649DC4, 0.0f, 0.0f));
    area[1] = min4(area[1], Of(512.0f, D_00649DC4, 0.0f, 0.0f));
    s32 alpha = (s32)((XF(area[1].q) - XF(area[0].q)) * (YF(area[1].q) - YF(area[0].q)) * 0.5f);
    area[0] = fixed4(area[0]);
    area[1] = fixed4(area[1]);
    s32 from = texel(X(area[0].q), Y(area[0].q));
    s32 to = texel(X(area[1].q), Y(area[1].q));
    p = func_003AFE58(p, 0x42, 0x64);
    p = func_003AFE58(p, 0x47, 0x31001);
    p = func_003B0AA8(p, 0x7C007C00, 0x7D007D00, from, to, alpha << 24);
    p = sendTexture(p, source, func_00283F34(), 128, 128);
    p = func_003AFE58(p, 0x3F, 0);
    p = func_003B0AA8(p, 0x7C007D00, 0x7C807D80, 0x100010, 0x1100110, 0x80808080);
    p = func_003AFE58(p, 0x3F, 0);
    p = func_003B0AA8(p, 0x7C007D80, 0x7C407DC0, 0x100110, 0x900190, 0x80808080);
    p = func_003AFE58(p, 0x3F, 0);
    p = func_003B0AA8(p, 0x7C007E00, 0x7C207E20, 0x100190, 0x5001D0, 0x80808080);
    p = func_003AFE58(p, 0x3F, 0);
    p = func_00283F54(p);
    p = func_003AFE58(p, 0x42, 0x64);
    p = func_003AFE58(p, 0x47, 0x31001);
    p = func_003B0AA8(p, place(0x7000, (0x800 - D_00649DC4 / 2) << 20), place(0x9000, (0x800 + D_00649DC4 / 2) << 20),
                      0x100210, 0x100210, 0x80000000ULL);
    func_003B7798(ctx, p);

    if (nearest < 50.0f)
        fade = (nearest + 50.0f) * 0.01f;
    fade = fade >? 0.0f;
    s128 axis = bits(transform(*world, Pack(0.0f, 0.0f, 10.0f, 1.0f)));
    u32 opacity = (u32)(s32)(fade * 255.0f) << 24;
    f32 aspect = 0.6428570747f;
    if (D_00649DC8 != 1)
        aspect = 0.8571428061f;
    for (s32 i = 0; i < 10; i++) {
        s32 id = func_0028A53C(func_0028A31C(), &D_0073F950[i].name);
        Key key;
        key.sort = 10001.0f;
        key.data = &id;
        key.count = 1;
        Sprite *s = &D_0073F950[i];
        s32 entry = func_003B7A00(ctx, &key);
        func_003B76D0(ctx, entry);
        u64 *p = func_003B7740(ctx, 0.0f);
        p = func_003AFE00(p, func_003AFB68(entry, 0));
        Vec spot = project(combined, add(scale((Vec)light, 1.0f - s->weight), scale((Vec)axis, s->weight)));
        Vec4 at;
        f32 wide = aspect * s->scale * 16.0f;
        f32 tall = s->scale * 16.0f;
        /* matching device: an empty statement that puts the size in front of the first store to the point. */
        asm("" : "+f"(tall) : "m"(at));
        u32 across = (s32)wide;
        u32 height = (s32)tall;
        u64 width = across;
        at = spot;
        f32 w = 1.0f / at[3];
        spot = mul(spot, Pack(w, w, w, 1.0f));
        at = spot;
        s128 pos = bits(toFixed(project(*screen, spot)));
        u32 y = Y(pos) - height / 2;
        u32 x = X(pos) - across / 2;
        p = func_003AFE58(p, 0x42, 0x8000000058ULL);
        p = func_003AFE58(p, 0x47, 0x33001);
        p = func_003AFD98(p, 8, 0x10, 0, 0, 0x50000008);
        u32 color = s->color | opacity;
        u32 size = s->size;
        p[0] = 0xD400000000008001ULL;
        p[1] = 0x5135135135130ULL;
        p[2] = 0x15C;
        p[3] = 0;
        p[4] = color;
        p[5] = corner(x, y);
        p[6] = size << 4;
        p[7] = color;
        p[8] = corner(x + width, y);
        p[9] = size << 20;
        p[10] = color;
        p[11] = corner(x, y + height);
        p[12] = (size << 20) | (size << 4);
        p[13] = color;
        p[14] = corner(x + width, y + height);
        p[15] = 0;
        p += 16;
        func_003B7798(ctx, p);
    }
}
