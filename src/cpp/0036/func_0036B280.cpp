#include "common.h"

/* 0 = idle, 1 = running, 2 = paused; inferred from the calls below. */
extern "C" {
extern s32 D_006981E4; /* state */
extern s32 D_006981E8; /* number of starts */
extern s8 D_00744D80;  /* guard of the handle */
extern s32 D_00744D88; /* handle */

s32 func_0036B250(); /* first button pressed */
s32 func_0036B264(); /* second button pressed */
s32 func_00363924();
void func_00362CD4(s32 handle);
void func_00362D14(s32 handle, u8 mode);
void func_00362D64(s32 handle);

/* Button test: the first button starts, pauses and resumes, the second one stops. */
void func_0036B280()
{
    if (!D_00744D80) {
        D_00744D80 = 1;
        D_00744D88 = 0;
    }
    if (D_006981E4 == 0) {
        if (func_0036B250()) {
            D_00744D88 = func_00363924();
            ++D_006981E8;
            D_006981E4 = 1;
        }
    } else if (D_006981E4 == 1) {
        if (func_0036B250()) {
            func_00362CD4(D_00744D88);
            D_006981E4 = 2;
        } else if (func_0036B264()) {
            func_00362D14(D_00744D88, 0);
            D_006981E4 = 0;
        }
    } else if (D_006981E4 == 2) {
        if (func_0036B250()) {
            func_00362D64(D_00744D88);
            D_006981E4 = 1;
        } else if (func_0036B264()) {
            func_00362D14(D_00744D88, 0);
            D_006981E4 = 0;
        }
    }
}
}
