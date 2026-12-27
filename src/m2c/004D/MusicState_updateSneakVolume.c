#include "common.h"
#include "m2c_macros.h"

f32 music_stepTowards(f32, f32, f32);
s32 music_getPlayerPosture(void);

/* Lowers the song of an ordinary area to a half while the hero crawls, a quarter while he hides; raises it when he
 * stands up or a monkey is alarmed. */
void MusicState_updateSneakVolume(void *arg0)
{
    s32 enabled;
    s32 duration;
    f32 step;

    enabled = 0;
    if (M2C_FIELD(arg0, u8 *, 0x58) != 0) {
        enabled = M2C_FIELD(arg0, s32 *, 4) == 1;
    }
    duration = 0;
    if (enabled != 0) {
        duration = music_getPlayerPosture();
    }
    if (duration != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x59) != 0) {
            step = 0.5f;
            step /= (f32) duration;
            M2C_FIELD(arg0, f32 *, 0x5C) = music_stepTowards(M2C_FIELD(arg0, f32 *, 0x5C), step, 0.01f);
        } else {
            step = 1.0f;
            M2C_FIELD(arg0, f32 *, 0x5C) = music_stepTowards(M2C_FIELD(arg0, f32 *, 0x5C), step, 0.2f);
        }
    } else {
        step = 1.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = music_stepTowards(M2C_FIELD(arg0, f32 *, 0x5C), step, 0.01f);
    }
    M2C_FIELD(arg0, _Bool *, 0x59) = 1U;
}
