/* matching device: -fno-exceptions lets the compiler save the first register in the delay slot of the first call; the rest
 * of the original file is src/game/bosses/common_*.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"

extern "C" {
u128 cameras_getEye(void);                   /* the position of the camera */
u128 cameras_getTarget(void);                   /* the point it looks at */
u128 simd_Vector_with(u128 v, s32 lane, f32 value); /* the vector with another x, y, z or w */
}


/* Where the camera looks, level: the unit vector without the difference in height. */
extern "C" u128 boss_getViewDirection(void)
{
    u128 from = cameras_getEye();
    u128 to = cameras_getTarget();
    u128 d = bits(difference(floats(to), floats(from)));
    LaneOf y = { &d, 1 };
    d = simd_Vector_with(d, 1, 0.0f);
    return bits(normalized(floats(d)));
}
