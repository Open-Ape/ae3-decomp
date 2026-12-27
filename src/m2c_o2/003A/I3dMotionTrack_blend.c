#include "common.h"

typedef struct { u128 rows[3]; } Transform;
typedef struct { u8 pad[0x24]; f32 *times; } Animation;
typedef struct Keys Keys;
typedef union { u16 *p[2]; u64 pair; } KeyPair;

extern u16 *I3dMotionTrack_findKey(Keys *, f32 *, f32);
extern s32 I3dMotionData_sampleKey(u16 *, Transform *, s32, Animation *, f32);
extern void I3dPosture_blend(Transform *, Transform *, Transform *, f32);

/* Samples one track in two motions, each at its own time, and mixes the results; the weight is the share of the first.
 * A track without keys is ignored. */
/* matching device: -O2 schedules the two key lookups around the transform calls. */
void I3dMotionTrack_blend(Transform *out, Animation *a, Keys *ka, Animation *b, Keys *kb, s32 mode,
                   f32 ta, f32 tb, f32 blend)
{
    Transform first, second;
    /* matching device: preserve the two 16-byte slots and the intervening 64-bit copy. */
    volatile union { KeyPair value; s128 slot; } keys, tmp;
    s32 haveA, haveB;

    tmp.value.p[0] = I3dMotionTrack_findKey(ka, a->times, ta);
    tmp.value.p[1] = I3dMotionTrack_findKey(kb, b->times, tb);
    keys.value = tmp.value;
    haveA = I3dMotionData_sampleKey(keys.value.p[0], &first, mode, a, ta);
    haveB = I3dMotionData_sampleKey(keys.value.p[1], &second, mode, b, tb);
    if (haveA) {
        if (haveB)
            I3dPosture_blend(out, &first, &second, blend);
        else
            *out = first;
    } else if (haveB) {
        *out = second;
    }
}
