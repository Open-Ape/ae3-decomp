#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

Vec *func_004585E0(Vec *out, Vec diagonal)
{
    register Vec unit asm("vf0"); /* matching device: VU0 constant */
    out[2] = __builtin_mips5900_vsub(11, diagonal, diagonal, diagonal);
    out[0] = __builtin_mips5900_vsub(14, diagonal, diagonal, diagonal);
    out[1] = __builtin_mips5900_vsub(13, diagonal, diagonal, diagonal);
    out[3] = unit;
    return out;
}
