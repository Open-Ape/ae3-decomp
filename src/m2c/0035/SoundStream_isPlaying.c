#include "common.h"

extern s32 *D_00742CB4;
extern s32 *SoundStream_getHandle(s32);
extern s32 SoundStream_Hndl_getVoicePosition(s8 *);

/* Tells whether the stream with this number is in use; with the second value set, only if it can already be heard. */
s32 SoundStream_isPlaying(s32 index, u8 strict)
{
    s32 result;
    if ((u32)index >= 2) {
        result = 0;
    } else {
        s32 *slot = SoundStream_getHandle(index);
        if (strict) {
            result = 0;
            if (slot == D_00742CB4 && slot[0] == 9)
                result = SoundStream_Hndl_getVoicePosition((s8 *)slot) != 0;
        } else {
            result = slot == D_00742CB4;
        }
    }
    return result;
}
