#include "common.h"

/* 0 = idle, 1 = running, 2 = paused; inferred from the calls below. */
extern "C" {
extern s32 D_006981E4; /* state */
extern s32 D_006981E8; /* number of starts */
extern s8 D_00744D80;  /* guard of the handle */
extern s32 D_00744D88; /* handle */

s32 SoundTester_isCirclePressed(); /* first button pressed */
s32 SoundTester_isTrianglePressed(); /* second button pressed */
s32 costumeBgm_play();
void bgm_pause(s32 handle);
void bgm_stop(s32 handle, u8 mode);
void bgm_resume(s32 handle);

/* Button test: the first button starts, pauses and resumes, the second one stops. */
void SoundTester_testCostumeSong()
{
    if (!D_00744D80) {
        D_00744D80 = 1;
        D_00744D88 = 0;
    }
    if (D_006981E4 == 0) {
        if (SoundTester_isCirclePressed()) {
            D_00744D88 = costumeBgm_play();
            ++D_006981E8;
            D_006981E4 = 1;
        }
    } else if (D_006981E4 == 1) {
        if (SoundTester_isCirclePressed()) {
            bgm_pause(D_00744D88);
            D_006981E4 = 2;
        } else if (SoundTester_isTrianglePressed()) {
            bgm_stop(D_00744D88, 0);
            D_006981E4 = 0;
        }
    } else if (D_006981E4 == 2) {
        if (SoundTester_isCirclePressed()) {
            bgm_resume(D_00744D88);
            D_006981E4 = 1;
        } else if (SoundTester_isTrianglePressed()) {
            bgm_stop(D_00744D88, 0);
            D_006981E4 = 0;
        }
    }
}
}
