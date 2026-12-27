#include "common.h"

void *SoundStream_getHandle(u32);

f32 SoundStream_Hndl_getTime(void *);
/* Returns the time of the stream with this number in seconds, 0 for a wrong number. */
f32 SoundStream_getTime(u32 arg0) {
    if (arg0 < 2U) {
        return SoundStream_Hndl_getTime(SoundStream_getHandle(arg0));
    }
    return 0.0f;
}
