/* matching device: -O2 schedules the flag test before the output store. */
#include "common.h"

int getPlayer(void);
void LineHit_construct(void *, s128, s128, s32, s32, s32);

typedef float v4sf __attribute__((vector_size(16)));

static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

/* Finds where the camera stands and what it looks at; if set, it moves along with the player but not through walls. */
void RangeCameraEntity_computeView(u8 *self, s128 *start, s128 *end)
{
    u8 hit[0x30] __attribute__((aligned(16)));
    s128 origin;
    s128 point;
    s128 result;

    *end = *(s128 *)(self + 0x1010);
    if (*(_Bool *)(self + 0x120)) {
        origin = *(s128 *)((u8 *)getPlayer() + 0x30);
        point = EE_vadd_xyzw(*(s128 *)(self + 0xF90),
                             EE_vsub_xyzw(origin, *(s128 *)(self + 0x10F0)));
        result = point;
        LineHit_construct(hit, point, *end, 0, 0, 0);
        if (hit[0x2C])
            result = *(s128 *)hit;
        *start = result;
    } else {
        *start = *(s128 *)(self + 0xF90);
    }
}
