#include "common.h"

typedef struct {
    u8 pad[0x10];
    u16 flags;
    u8 pad12[0x12];
    f32 *times;
} Table;

void I3dMotionData_readPosture(void *, u16 *, Table *);
u32 I3dMotionData_interpolateKeys(u16 *, Table *, void *, s32, f32);

/* Calculates the posture at a time from the key that was found for it; returns 0 if there is no key. Exactly on a key
 * nothing is interpolated. */
s32 I3dMotionData_sampleKey(u16 *key, void *out, s32 flags, Table *data, f32 time)
{
    f32 weight, start;
    f32 one = 1.0f;
    s32 success = 0;
    if (key && data) {
    /* matching device: constrain the lifetime of one. */
    __asm__("" : "+f"(one));
    start = data->times[key[0]];
    weight = one;
    if (!(time < start)) {
        weight -= (time - start) * data->times[key[1]];
        if (weight < 0.0f)
            weight = 0.0f;
    }
    if (weight == one) {
        I3dMotionData_readPosture(out, key, data);
    } else {
        s32 bits = flags & 0x222;
        if (bits && (data->flags & 4))
            flags = (flags & ~0x222) | (bits >> 1);
        I3dMotionData_interpolateKeys(key, data, out, flags, weight);
    }
        success = 1;
    }
    return success;
}
