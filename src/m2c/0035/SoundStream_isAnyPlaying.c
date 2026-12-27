#include "common.h"

typedef struct Mgr {
#ifdef VERSION_SCPS_15096
    u8 pad[0x24];
#else
    u8 pad[0x64];
#endif
    void *slots[2];
} Mgr;

extern Mgr D_00742C48;
extern s32 SoundStream_isPlaying(s32, u8);

/* Tells whether any of the two streams plays; with a value set, only if it can already be heard. */
s32 SoundStream_isAnyPlaying(u8 arg)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_00742C48.slots[i] != NULL && SoundStream_isPlaying(i, arg))
            return 1;
    }
    return 0;
}
