/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
static inline Vec Transform(const Vec *m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, m[0], v, 1, m[0]);
    r = __builtin_mips5900_vmaddbc(15, r, m[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m[3], v, 8, r);
}

extern u128 D_00708230;
void Matrix_construct(void *);
typedef s32 (*Method)(void *, u128, Vec *);

Vec entity_getHeadPosition(u8 *self)
{
    /* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    Vec m[4];
    Matrix_construct(m);
    if ((*(Method **)self)[3](self, D_00708230, m) & 0xFF)
        return Transform(m, z);
    /* The subtraction writes X, Z and W. The next instruction supplies Y. */
    Vec up;
    up = __builtin_mips5900_vsub(13, z, z, up);
    up = __builtin_mips5900_vaddbc(2, z, z, 8, up);
    Vec offset = __builtin_mips5900_vmulf(15, up, 4.0f, up);
    Vec pos = *(Vec *)(self + 48);
    return __builtin_mips5900_vadd(15, pos, offset, offset);
}
