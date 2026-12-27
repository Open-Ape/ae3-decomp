#include "common.h"

extern s32 D_00698204;
extern u8 D_00698200;
extern u32 D_00698208;
extern char D_007153E0[];
u32 SoundStream_open(const char *);
s32 SoundStream_play(u32);
s32 SoundStream_setLoop(u32, s32);
s32 SoundStream_close(u32);

/* Test that plays the stream pink_song in a loop while a debug switch is on; nothing turns it on. */
void SoundTester_testPinkSong(void)
{
    if (D_00698204 == 0) {
        if (D_00698200) {
            D_00698204 = 1;
            D_00698208 = SoundStream_open(D_007153E0);
            SoundStream_play(D_00698208);
            SoundStream_setLoop(D_00698208, 1);
        }
    } else if (D_00698204 == 1) {
        if (!D_00698200) {
            SoundStream_close(D_00698208);
            D_00698204 = 0;
        }
    }
}
