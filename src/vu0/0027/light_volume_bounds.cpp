/* Computes the world bounds of a light volume: everything, a sphere, or the eight corners of a box. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vf0 asm("vf0");

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32) const;
    void Insert(f32) const;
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
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

extern "C" u128 func_0044BD80(u128, s32, f32);

/* The inline form of func_0044BD80: replaces one lane of the vector. */
inline void Lane::Insert(f32 value) const
{
    u128 old = vector->q;
    v2di mask, word;
    s32 shift = 16 - index * 4;
    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: the float is masked as a raw register, without a move to an integer variable. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: one shift amount rotates the value and its mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
}

inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}
static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}
static inline Vec4 Min(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vmini(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}
static inline Vec4 Max(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vmax(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

struct Matrix { Vec4 x, y, z, w; };

static inline Vec4 operator*(const Matrix &m, const Vec4 &p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, (v4sf)m.x.q, (v4sf)p.q, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.y.q, (v4sf)p.q, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.z.q, (v4sf)p.q, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.w.q, vf0, 8, o);
    return Vec4((u128)o);
}

struct Volume {
    Matrix world;
    Vec4 size;
    Vec4 high, low; /* The world bounds. */
    s32 kind; /* -1 everywhere, 0 box, 1 sphere */
    s32 light;
};

extern "C" void func_0027AE00(Volume *volume)
{
    if (volume->kind == -1) {
        volume->low = Vec4(-5000.0f, -5000.0f, -5000.0f, 0.0f);
        volume->high = Vec4(5000.0f, 5000.0f, 5000.0f, 0.0f);
    } else if (volume->kind == 1) {
        f32 radius = volume->size[0];
        Vec4 extent(radius, radius, radius, 0.0f);
        volume->low = volume->world.w - extent;
        volume->high = volume->world.w + extent;
    } else if (volume->kind == 0) {
        volume->high = Vec4(-5000.0f, -5000.0f, -5000.0f, 0.0f);
        volume->low = Vec4(5000.0f, 5000.0f, 5000.0f, 0.0f);
        for (s32 i = 0; i < 8; i++) {
            Vec4 corner;
            corner[0].Insert(i & 1 ? -volume->size[0] : volume->size[0]);
            corner[1] = i & 2 ? -volume->size[1] : volume->size[1];
            corner[2] = i & 4 ? -volume->size[2] : volume->size[2];
            Vec4 p = volume->world * corner;
            volume->high = Max(p, volume->high);
            volume->low = Min(p, volume->low);
        }
    }
}
