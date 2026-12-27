#include "common.h"

extern volatile s32 D_00697D6C;
extern f32 game_pictureTime;

/* Gives the time in seconds since the sound system started, counted by the picture interrupt; the music measures its
 * playing time with it. */
f32 soundThread_getSeconds(void)
{
    return (f32)D_00697D6C * game_pictureTime;
}
