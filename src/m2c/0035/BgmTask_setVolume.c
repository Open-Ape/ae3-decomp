#include "common.h"

/* Sets the volume of the music from 0.0 to 1.0; used by the callers to fade music in and out. */
void BgmTask_setVolume(void *a, f32 x)
{
    void *p = *(void **)((u8 *)a + 0x14);
    s32 v = (s32)(x * 128.0f);
    if (v < 0) {
        v = 0;
    }
    if (v >= 0x80) {
        v = 0x7F;
    }
    *(s32 *)((u8 *)p + 0x10) = v;
}
