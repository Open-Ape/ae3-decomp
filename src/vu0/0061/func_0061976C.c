#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    u8 pad0[0x7D0];
    v4sf base;
    u8 pad7E0[0x950 - 0x7E0];
    v4sf step;
} Inner;

typedef struct {
    s32 f0;
    Inner *inner;
} Outer;

/* base + step * 200 */
v4sf func_0061976C(Outer *self)
{
    Inner *in = self->inner;
    v4sf t;
    t = __builtin_mips5900_vmulf(15, in->step, 200.0f, t);
    return __builtin_mips5900_vadd(15, in->base, t, t);
}
