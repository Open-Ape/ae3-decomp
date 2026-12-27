#include "common.h"
u8 SHandle_isAlive(s32);
/* Tells whether a sound effect still exists; probably the rest of an unfinished function. Nothing calls it. */
s32 sound_isAlive_betweenSetters(s32 handle) { return SHandle_isAlive(handle); }
