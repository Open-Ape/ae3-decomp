#include "common.h"

typedef struct {
    s32 held;
    s32 pressed;
} Pad;

extern u8 D_00742C60;
extern Pad pads_states;
extern s32 D_00697D50;
extern char D_00713E00[];

s32 SoundStream_open(char *);
void SoundStream_play(s32);
void SoundStream_setLoop(s32, s32);
s32 SoundStream_isPlaying(s32, s32);
void SoundStream_pause(s32);
void SoundStream_close(s32);

/* Test for developers: plays the song PINK_Y again and again, and pauses, resumes or ends it with buttons. */
void SoundStream_testWithPad(void)
{
    Pad *pad;

    if (!D_00742C60)
        return;
    pad = &pads_states;
    if (pad->pressed & 0x800) {
        if (D_00697D50 < 0) {
            D_00697D50 = SoundStream_open(D_00713E00);
            if (D_00697D50 >= 0) {
                SoundStream_play(D_00697D50);
                SoundStream_setLoop(D_00697D50, 1);
            }
        }
    } else if (pad->pressed & 0x4000) {
        if (D_00697D50 >= 0)
            SoundStream_close(D_00697D50);
        D_00697D50 = -1;
    }
    if (D_00697D50 < 0)
        return;
    if (SoundStream_isPlaying(D_00697D50, 0)) {
        if (pad->pressed & 0x400)
            SoundStream_pause(D_00697D50);
    } else {
        if (pad->pressed & 0x2000)
            SoundStream_play(D_00697D50);
    }
}
