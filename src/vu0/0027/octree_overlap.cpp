/* Tests of an octree node's box (center and half extents): whether it holds a second box completely, and whether
   a sphere touches it. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vec4 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Vec4((u128)__builtin_mips5900_ppacw(zw, xy));
}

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

/* True when any of the first three lanes compares that way. */
static inline u8 AnyGreater(Vec4 &a, Vec4 &b)
{
    if (a[0] > b[0] || a[1] > b[1] || a[2] > b[2]) return 1;
    return 0;
}

static inline u8 AnyLess(Vec4 &a, Vec4 &b)
{
    if (a[0] < b[0] || a[1] < b[1] || a[2] < b[2]) return 1;
    return 0;
}

struct Node {
    Vec4 center;
    Vec4 extent;
};

/* low and high are the corners of the second box. */
extern "C" bool func_0027B66C(Node *node, Vec4 low, Vec4 high)
{
    Vec4 min = node->center - node->extent;
    Vec4 max = node->center + node->extent;
    if (AnyGreater(min, low)) return false;
    return !AnyLess(max, high);
}

/* The sphere's radius is in the last lane of its center. */
extern "C" bool func_0027B8DC(Node *node, Vec4 sphere)
{
    Vec4 radius = MakeVec4(sphere[3], sphere[3], sphere[3], 0.0f);
    Vec4 min = node->center - node->extent - radius;
    Vec4 max = node->center + node->extent + radius;
    if (AnyGreater(min, sphere)) return false;
    return !AnyLess(max, sphere);
}
