/* sdpr2Pair_applyPan sets the stereo pan of two voices. SDPR2 was one translation unit in retail; GCC 2.96 marks a call to
 * a function already compiled earlier in the same file as nothrow (REG_EH_REGION note), so reorg's liveness scan goes
 * past the call to sdpr2Pair_computePan and sees v0 dead after the 'mode == 1' test: bne instead of bnel. With
 * sdpr2Pair_computePan only declared, the call stops the scan and the delay slot is annulled. sdpr2Pair_computePan is therefore
 * defined here first; it matches as well. */
#include "common.h"

typedef struct {
    s32 *x;
    s32 *y;
    s32 *scale0;
    s32 *scale1;
} SinCosTbl;

extern SinCosTbl D_0069DB80;
extern s32 sdpr2_getSurround(void);

extern void sdpr2_computePan(s32 scale, s32 angle, s32 *outx, s32 *outy, s32 *signx, s32 *signy);
extern s32 sdpr2Driver_setPan(s32 a, s32 b, s32 c, s32 d, s32 e);


void sdpr2Pair_computePan(s32 scale, s32 angle, s32 idx, s32 mode, s32 *outx, s32 *outy, s32 *signx, s32 *signy)
{
    if (mode == 1 || mode == 3)
        angle = (angle + 180) % 720;
    sdpr2_computePan(scale, angle, outx, outy, signx, signy);
    if (mode == 0 || mode == 3) {
        *outx *= D_0069DB80.scale0[idx];
        *outy *= D_0069DB80.scale0[idx];
    } else if (mode == 1 || mode == 2) {
        *outx *= D_0069DB80.scale1[idx];
        *outy *= D_0069DB80.scale1[idx];
    }
    *outx /= 2048;
    *outy /= 2048;
}

s32 sdpr2Pair_applyPan(s32 ch0, s32 ch1, s32 scale, s32 angle, s32 idx, s32 mode)
{
    s32 x, y, sx, sy;
    s32 r1, r2;

    if (mode == 0) {
        sdpr2Pair_computePan(scale, angle, idx, 0, &x, &y, &sx, &sy);
        if (sdpr2_getSurround() == 0) {
            sx = 1;
            sy = 1;
        }
        r1 = sdpr2Driver_setPan(ch0, x, y, sx, sy);
        sdpr2Pair_computePan(scale, angle, idx, 1, &x, &y, &sx, &sy);
        if (sdpr2_getSurround() == 0) {
            sx = 1;
            sy = 1;
        }
        r2 = sdpr2Driver_setPan(ch1, x, y, sx, sy);
    } else if (mode == 1) {
        sdpr2Pair_computePan(scale, angle, idx, 2, &x, &y, &sx, &sy);
        if (sdpr2_getSurround() == 0) {
            sx = 1;
            sy = 1;
        }
        r1 = sdpr2Driver_setPan(ch0, x, y, sx, sy);
        sdpr2Pair_computePan(scale, angle, idx, 3, &x, &y, &sx, &sy);
        if (sdpr2_getSurround() == 0) {
            sx = 1;
            sy = 1;
        }
        r2 = sdpr2Driver_setPan(ch1, x, y, sx, sy);
    }
    /* The original reads r1 and r2 before they are set when mode is neither 0 nor 1. */
    if (r1 == -1 && r2 == -1)
        return -1;
    return 0;
}
