#include "common.h"
#include "m2c_macros.h"

s32 I3dMotionTrack_blend(s32, void *, s32, void *, s32, s32, f32, f32, f32);

/* Mixes two motion files with one weight, where each track has its own time in both files. No caller in the game. */
void I3dMotionData_blendAtTimes(void *left, s32 dst, f32 *leftWeights, void *right, f32 *rightWeights,
                   s32 mode, f32 weight)
{
    s32 cursor;
    s32 offset;
    s32 i;
    /* matching device: keep the shared argument in s5 across the row loop. */
    register s32 shared asm("s5");
    u32 count;

    i = 0;
    count = M2C_FIELD(left, u16 *, 0x14);
    cursor = mode;
    shared = cursor;

    if (count != 0) {
        cursor = dst;
        offset = 0;
        do {
            I3dMotionTrack_blend(cursor, left, M2C_FIELD(left, s32 *, 0x1C) + offset,
                          right, M2C_FIELD(right, s32 *, 0x1C) + offset,
                          shared, leftWeights[i], rightWeights[i], weight);
            ++i;
            offset += 0xC;
            cursor += 0x30;
        } while (i < (s32)count);
    }
}
