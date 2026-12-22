#include "common.h"

/* Visibility of a sphere: tests its depth against the camera's near and far
 * distances and its centre against the four side planes of the view. */

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: names the VU constant register, whose w is one. */
register v4sf vf0 asm("vf0");

struct Vec4;

/* A lane of a vector, read when it is converted to a float. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the three nops before the EE lane selection. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    v4sf row[4];
};

struct View {
    u8 pad0[0xE0];
    Matrix toView;
    u8 pad120[0x1C0];
    Matrix toSidePlanes;
};

struct DepthRange {
    f32 nearest, farthest;
};

struct Camera {
    DepthRange *depth;
    View *view;
};

static inline f32 LaneX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 LaneZ(v4sf v)
{
    return LaneX((u128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0));
}

static inline f32 LaneW(v4sf v)
{
    v4si zw = (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0);
    zw = __builtin_mips5900_prot3w(zw);
    return LaneX((u128)zw);
}

/* The sphere's radius is in the last lane; its view depth is returned through `depth`. */
extern "C" bool func_00254304(Camera *self, v4sf sphere, f32 *depth)
{
    s32 outside = false;
    f32 radius = LaneW(sphere);
    /* matching device: one VU copy of the sphere serves both transforms. */
    register v4sf center asm("vf2") = sphere;
    View *view = self->view;
    v4sf sum, sides, inView;

    Matrix m;
    m.row[0] = view->toSidePlanes.row[0];
    sum = __builtin_mips5900_vmulbc(15, m.row[0], center, 1, sum);
    m.row[1] = view->toSidePlanes.row[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], center, 2, sum);
    m.row[2] = view->toSidePlanes.row[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], center, 4, sum);
    m.row[3] = view->toSidePlanes.row[3];
    sides = __builtin_mips5900_vmaddbc(15, sum, m.row[3], vf0, 8, sides);

    Matrix n;
    n.row[0] = view->toView.row[0];
    sum = __builtin_mips5900_vmulbc(15, n.row[0], center, 1, sum);
    n.row[1] = view->toView.row[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, n.row[1], center, 2, sum);
    n.row[2] = view->toView.row[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, n.row[2], center, 4, sum);
    /* matching device: the last row is stored after the first result. */
    v4sf last = view->toView.row[3];
    inView = __builtin_mips5900_vmaddbc(15, sum, last, vf0, 8, inView);
    Vec4 distance;
    distance.q = (u128)sides;
    n.row[3] = last;

    f32 z = LaneZ(inView);
    if (depth)
        *depth = z;

    if (z < self->depth->nearest - radius || self->depth->farthest < z ||
        distance[0] < -radius || distance[1] < -radius ||
        distance[2] < -radius || distance[3] < -radius)
        outside = true;
    return !(u8)outside;
}
