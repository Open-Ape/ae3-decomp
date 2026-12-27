#include "common.h"

extern s32 D_006981FC;
extern u8 D_006981FA;
extern void *D_006981D8;
extern s32 D_00697F3C;
extern char D_007153B8[], D_007153C8[], D_007153D8[];
s32 SoundBdLoader_request(void *, const char *, s32, const char *, const char *, s32);

/* Test that loads the short music for a cleared stage while a debug switch is on; nothing turns it on. */
void SoundTester_testClearMusic(void)
{
    if (D_006981FC == 0) {
        if (D_006981FA)
            D_006981FC = 1;
    } else if (D_006981FC == 1) {
        SoundBdLoader_request(D_006981D8, D_007153B8, D_00697F3C, D_007153C8, D_007153D8, 0);
        D_006981FC = 2;
    } else if (D_006981FC == 2) {
        if (!D_006981FA)
            D_006981FC = 0;
    }
}
