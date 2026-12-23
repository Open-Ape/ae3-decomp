#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

struct Name {
    u128 lo, hi;
};

struct Matrix {
    u128 r[4];
};

/* A collision shape. The two end points are stored lane by lane. */
struct Shape {
    u8 pad[0x20];
    Name kind;
    f32 lift;
    f32 blend;
    f32 power;
    f32 x[2], y[2], z[2];
    f32 radius;

    bool is(const Name &name) const { return equalHalf(kind.lo, name.lo) && equalHalf(kind.hi, name.hi); }
};

struct Body {
    u8 pad[8];
    Shape *shape;
};

extern "C" {
extern const char D_0071CE90[], D_0071CEA0[];
Name Octaword_fromText(const char *) throw();
void func_00285EEC(u128, s32, f32, f32);
void func_00285FD4(u128, u128, s32, s32, f32, f32, f32);
}

static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack two pairs of float words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf operator*(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0]), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1]), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2]), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3]), p, 8, t);
}

static inline u128 Add(v4sf a, u128 b)
{
    v4sf o = F(b);
    return (u128)__builtin_mips5900_vadd(15, a, F(b), o);
}

/* v with its w lane set to w. */
static inline u128 WithW(u128 v, f32 w)
{
    v4si t;
    /* matching device: pack the float word beside the vector's even lanes. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

extern "C" void func_00384EF8(Body **self, const Matrix &world, s32 owner)
{
    Shape *shape = (*self)->shape;
    if (!shape)
        return;
    if (shape->is(Octaword_fromText(D_0071CE90))) {
        v4sf a = world * F(MakeVec4(shape->x[1], shape->y[1], shape->z[1], 1));
        v4sf b = world * F(MakeVec4(shape->x[0], shape->y[0], shape->z[0], 1));
        u128 lift = MakeVec4(0, shape->lift, 0, 0);
        func_00285FD4(WithW(Add(a, lift), 1), WithW(Add(b, lift), 1), owner, 0, shape->power, shape->radius,
                      shape->blend);
    } else if (shape->is(Octaword_fromText(D_0071CEA0))) {
        v4sf a = world * F(MakeVec4(shape->x[1], shape->y[1], shape->z[1], 1));
        u128 lift = MakeVec4(0, shape->lift, 0, 0);
        func_00285EEC(WithW(Add(a, lift), 1), owner, shape->radius, shape->power);
    }
}
