#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" {
f32 *attrVolumes_find(u128);

f32 monkey_getWaterHeight(u128 v)
{
    f32 *p = attrVolumes_find(v);
    return p ? p[1] : GetX((v4sf)__builtin_mips5900_prot3w((v4si)v));
}
}
