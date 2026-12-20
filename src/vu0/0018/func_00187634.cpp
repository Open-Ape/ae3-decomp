/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* The three edge planes, neighbour indices and callback suggest a triangle query. */
struct Mesh;
struct Triangle;
struct EdgeListener {
    virtual void blocked(Triangle *, const s128 *, s32 count, s32 edge);
};

struct Triangle {
    s128 position;
    Mesh *mesh;
    u8 pad[12];
    s128 planes[3];
    s32 neighbour[3];
    bool blocked;
    EdgeListener *listener;
};

extern "C" {
s32 func_0021B788(Mesh *, s128, f32);
s128 func_0021BEA8(Mesh *, s128, s128, Mesh **, bool *);
f32 func_0049E974(s128);
}

static inline f32 dot(Vec v, Vec w)
{
    Vec sum = __builtin_mips5900_vmul(15, v, w, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 x;
    /* matching device: extract the low word of the packed sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum));
    return x;
}

extern "C" s128 func_00187634(Triangle *tri, const s128 *target)
{
    if (!tri->mesh)
        return *target;
    if ((u8)func_0021B788(tri->mesh, *target, 0.0f)) {
        tri->position = *target;
        return *target;
    }
    Mesh *other = 0;
    s128 result = func_0021BEA8(tri->mesh, tri->position, *target, &other, 0);
    if (!other || other == tri->mesh || !(u8)func_0021B788(other, result, 0.0f)) {
        s32 count = 0;
        s32 mask = 0;
        for (s32 i = 0; i < 3; ++i) {
            s128 plane = tri->planes[i];
            if (dot((Vec)plane, (Vec)*target) + func_0049E974(plane) < 0.0f) {
                ++count;
                mask = 1 << i;
            }
        }
        if (tri->listener)
            tri->listener->blocked(tri, target, count, mask);
        tri->blocked = true;
        return tri->position;
    }
    tri->position = result;
    tri->mesh = other;
    return result;
}
