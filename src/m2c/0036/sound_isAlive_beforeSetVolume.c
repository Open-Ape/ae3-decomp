#include "common.h"

u8 SHandle_isAlive();

/* Tells whether a sound effect still exists; probably the rest of an unfinished function. Nothing calls it. */
s32 sound_isAlive_beforeSetVolume(s32 arg0) {
    return SHandle_isAlive(arg0);
}
