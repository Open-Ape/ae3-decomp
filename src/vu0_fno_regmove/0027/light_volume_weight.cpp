/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic and -fno-regmove for its register choice. */
/* Returns how strongly a light volume affects a point: 0 outside, 1 inside, and a ramp over the margin that
   the point carries in W. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 v = vector->q;
    s32 n = index * 4;
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(n), "r"(v));
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vec4 operator-(Vec4 a, Vec4 b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}
struct Matrix { Vec4 x, y, z, w; };

struct Volume {
    Matrix world;
    Vec4 size;
    Vec4 high, low;
    s32 kind; /* -1 everywhere, 0 box, 1 sphere */
    s32 light;
};

static inline Vec4 Abs(const Vec4 &a)
{
    v4sf o;
    o = __builtin_mips5900_vabs(15, (v4sf)a.q, o);
    return Vec4((u128)o);
}

static inline f32 First(v4sf v)
{
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Dot(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vmul(15, (v4sf)a.q, (v4sf)b.q, o);
    o = __builtin_mips5900_vaddbc(11, o, o, 2, o);
    o = __builtin_mips5900_vaddbc(15, o, o, 4, o);
    return First(o);
}

static inline bool AnyPositive(Vec4 &a)
{
    if (a[0] > 0.0f || a[1] > 0.0f || a[2] > 0.0f) return true;
    return false;
}

/* matching device: the comparison passes through a bool, as an inlined predicate would return it. */
static inline bool AsBool(bool b) { return b; }

extern "C" f32 func_004748AC(Vec4, Vec4);

extern "C" f32 func_0027B164(Volume *volume, Vec4 point)
{
    if (volume->kind == -1) return 1.0f;
    if (volume->kind == 0) {
        Vec4 d = point - volume->world.w;
        f32 margin = point[3];
        Vec4 e = Abs(Vec4(Dot(d, volume->world.x), Dot(d, volume->world.y), Dot(d, volume->world.z), 0.0f));
        e = e - volume->size - Vec4(margin, margin, margin, 0.0f);
        if (AnyPositive(e)) return 0.0f;
        f32 best = margin * -2.0f;
        if (AsBool(best < e[0])) best = e[0];
        if (AsBool(best < e[1])) best = e[1];
        if (AsBool(best < e[2])) best = e[2];
        best = best / (margin * -2.0f) <? 1.0f;
        /* matching device: an empty statement that fixes the order around the minimum. */
        asm("" : "+f"(best));
        return best;
    }
    /* matching device: the W index is a variable set before the call. */
    s32 last = 3;
    Vec4 d = point - volume->world.w;
    f32 length = __builtin_sqrtf(func_004748AC(d, d));
    f32 reach = volume->size[0] + point[last];
    if (reach < length) return 0.0f;
    return (reach - length) / (point[last] * 2.0f) <? 1.0f;
}
