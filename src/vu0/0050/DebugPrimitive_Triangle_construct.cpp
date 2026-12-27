/* Builds a triangle item from three point and colour pairs. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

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

struct Corner { u128 point, color; };

struct Item {
    void *vtable;
    bool blend, depthOff, translucent;
    Corner corner[3];
    s32 kind;
};

extern "C" u8 DebugPrimitive_Triangle_vtable[]; /* vtable of the triangle item */

extern "C" void DebugPrimitive_Triangle_construct(Item *self, u128 p0, u128 c0, u128 p1, u128 c1, u128 p2, u128 c2, s32 kind)
{
    self->vtable = DebugPrimitive_Triangle_vtable;
    self->depthOff = self->blend = true;
    self->translucent = false;
    self->kind = kind;
    self->corner[0].point = setW(p0, 1.0f);
    self->corner[0].color = c0;
    self->corner[1].point = setW(p1, 1.0f);
    self->corner[1].color = c1;
    self->corner[2].point = setW(p2, 1.0f);
    self->corner[2].color = c2;
    if (getW(c0) != 1.0f || getW(c1) != 1.0f || getW(c2) != 1.0f)
        self->translucent = true;
}
