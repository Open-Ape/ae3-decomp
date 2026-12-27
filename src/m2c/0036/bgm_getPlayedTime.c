#include "common.h"

s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
f32 BgmTask_getTime(void *);

/* Tells for how many seconds a piece of background music has been playing, 0 if it does not exist; the dance of the
 * genie follows it. */
f32 bgm_getPlayedTime(s32 handle) {
    s32 valid = SHandle_isAlive(handle) & 0xFF;
    f32 result = 0.0f;
    if (valid)
        result = BgmTask_getTime((void *)SHandle_h2p(handle));
    return result;
}
