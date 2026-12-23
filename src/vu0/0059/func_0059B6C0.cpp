#include "common.h"

namespace {
/* Layouts inferred from the vector copies and the effect constructor call. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct Vec4 { u128 q; };
struct Size { f32 radius; f32 pad[3]; } __attribute__((aligned(16)));
struct Matrix { Vec4 r[4]; };
struct Actor {
    u8 pad[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x1B0];
    u128 velocity;
    u8 pad220[0x2C];
    f32 climb;
    u8 pad250[0x210];
    f32 scale;
};
struct Point { Vec4 position; Size size; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x14];
    f32 angle;
    u8 pad3C[4];
    s64 serial;
    u8 pad48[8];
    Point points[3];
};
struct Shot { const void *vt; u8 pad[0x5C]; };
struct Entry { u8 pad[0x20]; f32 power; };

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}
static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pack(x, y);
    u128 zw = pack(z, w);
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}
static inline Vec setY(Vec v, f32 y)
{
    Words low;
    /* matching device: insert a height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }

/* matching device: convert each packed row inline to preserve the matrix store order. */
static inline Vec row(u128 a) { return (Vec)a; }

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, row(m.r[0].q), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, row(m.r[1].q), v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, row(m.r[2].q), v, 4, t);
}

static inline f32 truncate(f32 value)
{
    f32 result;
    /* matching device: round to a whole number without leaving the FPU. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(result) : "f"(value));
    return result;
}
static inline f32 reduce(f32 value, f32 period) { return value - truncate(value / period) * period; }

/* Wraps an angle to [-pi, pi]. */
static inline f32 wrap(f32 angle)
{
    /* matching device: an empty loop keeps the angle ahead of the zero it is compared with. */
    while (0) { }
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}
}

extern "C" {
extern void *D_00697CF4;
extern void *D_00697CF8;
extern const u8 D_006B2ED0[];
extern const char D_0070E878[];
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u128 func_0044BD3C(f32, f32, f32, f32);
Entry *func_0034AAC0(void *, const char *);
void *_Znwj(u32);
void func_0035179C(Shot *, Actor *, s64, f32, s32, Vec4 *, Vec4 *);
void func_0031C314(void *, Shot *);

static inline Matrix rotateY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = vec4(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return m;
}

/* Places three points around the actor and starts a shot at each. */
void func_0059B6C0(Action *self)
{
    Actor *actor = self->actor;
    Vec base = add(setY((Vec)actor->position, actor->height),
                   setY(scale(setY((Vec)actor->velocity, actor->climb), actor->scale), 0.0f));
    Vec center = add(base, (Vec)vec4(0.0f, 8.0f, 0.0f, 0.0f));
    for (s32 i = 0; i < 3; i++) {
        Matrix m = rotateY(wrap(reduce(self->angle, 2.0943949f) + i * 2.0943949f));
        Vec offset = (Vec)vec4(0.0f, 0.0f, 7.0f, 0.0f);
        Vec turned = rotate(m, offset);
        Vec sum = add(center, turned);
        Point point;
        point.position.q = (u128)sum;
        point.size.radius = 3.0f;
        self->points[i] = point;
        f32 power = func_0034AAC0(D_00697CF4, D_0070E878)->power;
        Shot *shot = (Shot *)_Znwj(sizeof(Shot));
        func_0035179C(shot, self->actor, self->serial, power, 0, &self->points[i].position, &self->points[i].position);
        shot->vt = D_006B2ED0;
        func_0031C314(D_00697CF8, shot);
    }
}
}
