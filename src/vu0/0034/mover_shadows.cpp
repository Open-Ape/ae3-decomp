/* Draws the five ground shadows below the mover, one for each tracked joint. */
/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* The result reuses the squared length. */
static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec forwardAxis()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(getX(dot3(v, v)));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

struct Matrix {
    Vec x, y, z;
    Vec pos;
};

static inline Vec transform(Vec x, Vec y, Vec z, Vec v, Vec pos)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, pos, unit, 8, v);
}

/* One shadow: the joint, its size and strength, and its weight against the base joint. */
struct Shadow {
    s32 joint;
    f32 size, strength, weight;
};

/* Field names inferred from the shadow placement. */
struct Mover {
    u8 pad0[0x1B0];
    Vec velocity;
    u8 pad1C0[0x300 - 0x1C0];
    Vec ground;
    u8 pad310[0x10];
    Vec up;
    u8 pad330[0x477 - 0x330];
    u8 visible;
    u8 pad478[0x490 - 0x478];
    Matrix joints[11];
    u8 pad750[0x840 - 0x750];
    s32 action;
};

extern "C" {
void Matrix_construct(Matrix *);
void shadow_addAt(Matrix *, f32, f32);
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: issue min.s right after the product it reads. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" void PlayerBody_drawShadows(Mover *self)
{
    if (!self->visible)
        return;
    if (self->action == 0x29 || self->action == 0xC || self->action == 0x17)
        return;
    f32 speed = length(self->velocity) * 0.70710653f;
    if (speed < 0.1f)
        return;
    Shadow shadows[5] = {
        { 9, 4.0f, 0.35f, 0.7f },
        { 10, 4.0f, 0.35f, 0.7f },
        { 7, 5.0f, 0.4f, 0.4f },
        { 8, 5.0f, 0.4f, 0.4f },
        { 1, 5.5f, 0.7f, 1.0f },
    };
    for (s32 i = 0; i < 5; i++) {
        const Shadow &shadow = shadows[i];
        Matrix basis;
        Matrix_construct(&basis);
        Words ground = *(Words *)&self->ground;
        Vec up = self->up;
        Vec side = normalized(cross(up, forwardAxis()));
        basis.x = side;
        Vec top = normalized(up);
        basis.y = top;
        Vec front = normalized(cross(side, top));
        f32 weight = shadow.weight;
        f32 rest = 1.0f - weight;
        f32 y = getX((Vec)__builtin_mips5900_prot3w(ground));
        Vec base = (Vec)ground;
        *(s128 *)&basis.pos = (s128)ground;
        Vec far = self->joints[5].pos;
        s32 joint = shadow.joint;
        far = scale(far, rest);
        /* matching device: the quad store keeps the joint number load below it. */
        *(s128 *)&basis.z = (s128)front;
        const Vec *jointPos = &self->joints[joint].pos;
        Vec near = *jointPos;
        f32 size = shadow.size;
        near = scale(near, weight);
        Vec point = add(far, near);
        f32 h = getY(point);
        f32 strength = shadow.strength;
        f32 rise = h - y;
        Vec offset = sub(setY(point, y), base);
        f32 fade = minimum(rise * 0.0454545431f, 1.0f);
        basis.pos = transform(side, top, front, offset, base);
        shadow_addAt(&basis, size * (fade * 0.75f + 1.0f) * speed,
                      strength * (1.0f - fade * 0.7f));
    }
}
