#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern "C" {

u128 func_00468E24(v4sf *m, u128 a)
{
    v4sf v = (v4sf)a;
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, m[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[2], v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m[3], v, 8, o);
    return (u128)o;
}
}
