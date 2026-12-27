#include "common.h"

s32 sound_getStopCount(void);
s32 sdpr2_getStatus(s32 id);

/* Tells whether a sound with a place is still going on; no if all sounds were reset since it began. */
s32 SoundEffect_isPlaying(u8 *p) {
    s32 st;

    if (*(s32 *)(p + 0x90) != sound_getStopCount()) {
        return 0;
    }
    if (p[0x54] != 0) {
        return 1;
    }
    if (p[0x80] != 0) {
        return 1;
    }
    if (*(s32 *)(p + 0x60) < 4) {
        return 1;
    }
    st = sdpr2_getStatus(*(s32 *)(p + 0x6C));
    if (st == -1) {
        return 0;
    }
    if (st == 0) {
        return 0;
    }
    if (st == 2) {
        return 1;
    }
    return st == 1;
}
