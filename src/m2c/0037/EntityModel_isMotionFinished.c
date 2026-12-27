#include "common.h"

extern f32 Animator_getTime(s32, s32);
extern f32 Animator_getLength(s32, s32);
extern f32 game_pictureTime;

/* True when the animation of the model is less than two pictures before its end; states use it to wait for the end of
 * a movement. */
s32 EntityModel_isMotionFinished(void *self)
{
    s32 id = (**(s32 ***)self)[0xFC / 4];
    if (id) {
        f32 a = Animator_getTime(id, 0);
        f32 b = Animator_getLength(id, 0);
        if (b - 2.0f * game_pictureTime <= a)
            return 1;
    }
    return 0;
}
