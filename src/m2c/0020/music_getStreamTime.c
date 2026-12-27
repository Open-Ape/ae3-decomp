#include "common.h"
#include "m2c_macros.h"

f32 SoundStream_getTime();
extern void *D_006477E8;

/* Position in seconds of the streamed song, or -1 if none plays; Pink's fight follows it. */
f32 music_getStreamTime(void)
{
    s32 temp_t7;

    temp_t7 = M2C_FIELD(D_006477E8, s32 *, 0x48);
    if (temp_t7 >= 0) {
        return SoundStream_getTime(temp_t7);
    }
    return -1.0f;
}
