#include "common.h"
#include "m2c_macros.h"

s32 SoundStream_open(const char *);
s32 SoundStream_close(u32);
s32 SoundStream_play(u32);
s32 SoundStream_stop(u32, s32);
s32 SoundStream_setVolume(u32, s32);
f32 SoundConfig_getMusicVolume(s32, f32);

extern void *D_006477E8;
extern s32 D_006981A8;

#define HANDLE(p) M2C_FIELD(p, s32 *, 0x48)

/* Plays a song that is streamed from the disc, for example in boss fights, and ends the previous one; without a name
 * it only ends it. */
void music_playStream(const char *name)
{
    void *state = D_006477E8;
    s32 old = HANDLE(state);

    if (old >= 0) {
        SoundStream_stop(old, 1);
        SoundStream_close(HANDLE(state));
        HANDLE(state) = -1;
    }
    if (name) {
        void *owner;
        s32 gain;
        f32 level = SoundConfig_getMusicVolume(D_006981A8, 1.0f);

        gain = (s32)(level * 100.0f);
        owner = D_006477E8;
        HANDLE(owner) = SoundStream_open(name);
        SoundStream_setVolume(HANDLE(D_006477E8), gain);
        SoundStream_play(HANDLE(D_006477E8));
        if ((u32)(M2C_FIELD(D_006477E8, s32 *, 4) - 6) < 2U) {
            s32 handle = HANDLE(D_006477E8);
            if (handle >= 0) {
                SoundStream_setVolume(handle, 0);
            }
        }
    }
}
