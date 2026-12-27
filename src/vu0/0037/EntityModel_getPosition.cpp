#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

struct Obj {
    u8 pad[16];
    v4sf m[4];
};

extern "C" {

/* World position of the origin of the model, taken from the matrix of its last draw preparation. */
u128 EntityModel_getPosition(Obj **self)
{
    Obj *o = *self;
    v4sf v = vz;
    v4sf t, r;
    t = __builtin_mips5900_vmulbc(15, o->m[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, o->m[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, o->m[2], v, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, o->m[3], v, 8, r);
    return (u128)r;
}
}
