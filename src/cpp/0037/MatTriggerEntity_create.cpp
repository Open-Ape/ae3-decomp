#include "game/entity/MatTriggerEntity.h"

typedef simd::Octaword Name;

extern "C" void MatTriggerEntity_construct(MatTriggerEntity *, s32, s32, s32, u128, u128, s32, s32,
                              s32, s32, const Name &, const Name &, u8);

/* Makes a mat that works as a switch from the values of the stage script. */
extern "C" MatTriggerEntity *MatTriggerEntity_create(s32 a, s32 b, s32 c, u128 x, u128 y, s32 d, s32 e,
                                    u8 f, u8 g, const Name &first, const Name &second, u8 h)
{
    Name n1 = first;
    Name n2 = second;
    MatTriggerEntity *p = (MatTriggerEntity *)::operator new(sizeof(MatTriggerEntity));
    /* matching device: keep the first byte argument in s1 across allocation. */
    register u32 flag asm("s1") = f;
    asm("" : "+r"(flag));
    MatTriggerEntity_construct(p, a, b, c, x, y, d, e, flag, g, n1, n2, h);
    return p;
}
