/*
 * Whether the camera can see a sphere: compares its distance with the nearest and the farthest one of the camera and its middle
 * with the four side planes of the view. A part of i3d_manager.cpp; it matches only with an option of its own (build.flags).
 */

#include "game/types.h"
#include "game/models/i3d_manager.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Halves __attribute__((vector_size(16)));

/* The register of the vector unit that always holds (0, 0, 0, 1). */
register simd::Floats vf0 asm("vf0");

/* Four rows as the vector unit takes them. */
struct FloatMatrix {
    simd::Floats row[4];
};

struct ElementVector;

/* One float of a vector. */
struct VectorElement {
    ElementVector *const vector;
    const s32 index;
    VectorElement(ElementVector *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct ElementVector {
    u128 quad;
    VectorElement operator[](s32 i) { return VectorElement(this, i); }
};

inline VectorElement::operator f32() const
{
    u128 shifted;
    /* The instruction that sets the shift needs three others before it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

static inline f32 getX(u128 vector)
{
    f32 value;
    asm("sll %0,%1,0" : "=r"(value) : "r"(vector));
    return value;
}

static inline f32 getZ(simd::Floats vector)
{
    return getX((u128)__builtin_mips5900_pcpyud((Halves)vector, (Halves)(s128)0));
}

static inline f32 getW(simd::Floats vector)
{
    Words zw = (Words)__builtin_mips5900_pcpyud((Halves)vector, (Halves)(s128)0);
    zw = __builtin_mips5900_prot3w(zw);
    return getX((u128)zw);
}

extern "C" bool SceneCamera_isVisible(SceneCamera *self, simd::Floats sphere, f32 *depth)
{
    s32 outside = false;
    f32 radius = getW(sphere);
    /* matching device: one VU copy of the sphere serves both transforms. */
    register simd::Floats center asm("vf2") = sphere;
    CameraView *view = self->view;
    simd::Floats sum, sides, inView;

    FloatMatrix m;
    m.row[0] = view->toSides.row[0];
    sum = __builtin_mips5900_vmulbc(15, m.row[0], center, 1, sum);
    m.row[1] = view->toSides.row[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], center, 2, sum);
    m.row[2] = view->toSides.row[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], center, 4, sum);
    m.row[3] = view->toSides.row[3];
    sides = __builtin_mips5900_vmaddbc(15, sum, m.row[3], vf0, 8, sides);

    FloatMatrix n;
    n.row[0] = view->toCamera.row[0];
    sum = __builtin_mips5900_vmulbc(15, n.row[0], center, 1, sum);
    n.row[1] = view->toCamera.row[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, n.row[1], center, 2, sum);
    n.row[2] = view->toCamera.row[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, n.row[2], center, 4, sum);
    /* matching device: the last row is stored after the first result. */
    simd::Floats last = view->toCamera.row[3];
    inView = __builtin_mips5900_vmaddbc(15, sum, last, vf0, 8, inView);
    ElementVector distance;
    distance.quad = (u128)sides;
    n.row[3] = last;

    f32 z = getZ(inView);
    if (depth)
        *depth = z;

    if (z < self->lens->nearest - radius || self->lens->farthest < z ||
        distance[0] < -radius || distance[1] < -radius ||
        distance[2] < -radius || distance[3] < -radius)
        outside = true;
    return !(u8)outside;
}
