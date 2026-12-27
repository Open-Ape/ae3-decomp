/* Builds a sphere item: a uniform scale with the position in the last row. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 setW(u128 v, f32 w)
{
    Words t;
    /* matching device: pack the new lane next to the kept ones. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)v);
}

static inline f32 getX(Words v)
{
    f32 x;
    /* matching device: the low word of a vector as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getW(u128 v)
{
    return getX(__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)));
}

struct Matrix { u128 x, y, z, w; };

struct Item {
    void *vtable;
    bool blend, depthOff, translucent;
    Matrix transform;
    u128 color;
    s32 id;
};

extern "C" {
extern u8 DebugPrimitive_Sphere_vtable[]; /* vtable of the sphere item */
void Matrix_construct(Matrix *);
}

extern "C" void DebugPrimitive_Sphere_constructAt(Item *self, u128 position, u128 color, s32 id, f32 radius)
{
    self->vtable = DebugPrimitive_Sphere_vtable;
    self->depthOff = self->blend = true;
    self->translucent = false;
    Matrix_construct(&self->transform);
    self->id = id;
    self->color = color;
    self->transform.x = makeVec4(radius, 0.0f, 0.0f, 0.0f);
    self->transform.y = makeVec4(0.0f, radius, 0.0f, 0.0f);
    self->transform.z = makeVec4(0.0f, 0.0f, radius, 0.0f);
    self->transform.w = setW(position, 1.0f);
    if (getW(color) != 1.0f) {
        /* matching device: a separate variable, so the value is not shared with the first two flags. */
        bool on = true;
        self->translucent = on;
    }
}
