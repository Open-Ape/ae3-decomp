#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern "C" {

/* Adds a turning force about an axis with the given strength; nothing calls it. */
void RigidBody_addTorque(v4sf *p, u128 v, f32 x)
{
    v4sf a = (v4sf)v;
    a = __builtin_mips5900_vmulf(15, a, x, a);
    p[15] = __builtin_mips5900_vadd(15, p[15], a, p[15]);
}
}
