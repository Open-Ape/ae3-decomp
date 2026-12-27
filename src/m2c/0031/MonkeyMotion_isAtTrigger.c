#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;

/* True in the one frame in which the motion reaches the trigger event with the given number; nobody is known to call it. */
s32 MonkeyMotion_isAtTrigger(void *self, s32 index)
{
    void *p = *(void **)self;
    f32 start = M2C_FIELD(self + (index << 2), f32 *, 4);
    f32 pos = M2C_FIELD(p, f32 *, 0x100);
    f32 span = game_pictureTime * M2C_FIELD(p, f32 *, 0xF8);
    s32 result = 0;
    if (start <= pos && pos < start + span)
        result = 1;
    return result;
}
