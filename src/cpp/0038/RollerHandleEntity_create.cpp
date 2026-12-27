#include "game/entity/RollerHandleEntity.h"

/* The two 32-byte records are passed to the initializer as local copies. */
typedef simd::Octaword Name;

extern "C" void RollerHandleEntity_construct(RollerHandleEntity *, s32, s32, s32, s32, u128, u128,
                              const Name &, const Name &, f32, f32, f32, f32);

/* Makes a handle that turns when it is hit, with models, place, angle, push and friction from the level script. */
extern "C" RollerHandleEntity *RollerHandleEntity_create(s32 a, s32 b, s32 c, s32 d, u128 u, u128 v,
                                    const Name &first, const Name &second, f32 x, f32 y, f32 z, f32 w)
{
    Name n1 = first;
    Name n2 = second;
    RollerHandleEntity *p = (RollerHandleEntity *)::operator new(sizeof(RollerHandleEntity));
    RollerHandleEntity_construct(p, a, b, c, d, u, v, n1, n2, x, y, z, w);
    return p;
}
