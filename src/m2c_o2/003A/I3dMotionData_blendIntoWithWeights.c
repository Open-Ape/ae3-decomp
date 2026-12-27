#include "common.h"

typedef struct {
    u8 pad[0x14];
    u16 count;
    u8 pad16[6];
    u8 *tracks;
    u8 pad20[4];
    f32 *times;
} Animation;

typedef struct { u128 rows[3]; } Transform;

u16 *I3dMotionTrack_findKey(void *, f32 *, f32);
s32 I3dMotionData_sampleKey(u16 *, Transform *, s32, Animation *, f32);
void I3dPosture_blend(Transform *, Transform *, Transform *, f32);

/* Mixes a motion file at one time into existing postures, with a weight of its own for each track. No caller in the
 * game. */
void I3dMotionData_blendIntoWithWeights(Animation *anim, Transform *dest, f32 *weights, s32 mode, f32 time)
{
    Transform value;
    s32 count = anim->count;
    s32 i;
    for (i = 0; i < count; i++) {
        u16 *keys = I3dMotionTrack_findKey(anim->tracks + i * 12, anim->times, time);
        if (I3dMotionData_sampleKey(keys, &value, mode, anim, time))
            I3dPosture_blend(dest + i, dest + i, &value, weights[i]);
    }
}
