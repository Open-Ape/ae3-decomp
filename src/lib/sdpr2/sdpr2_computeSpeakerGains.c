#include "common.h"

/* Five output gains (a..e), filled by sdpr2_computeSpeakerGains. */
typedef struct { s32 a, b, c, d, e; } Sdpr2Info;

extern s32 *D_0069DB88;   /* per-index scale, mode 0 */
extern s32 *D_0069DB8C;   /* per-index scale, mode 1 (angle turned 180) */
extern s32 D_0069CC30[];  /* 181-entry gain curve; an entry of -0x1000 counts as 0 */

/*
 * Splits a volume between the two speakers either side of an angle (0..359 degrees). The
 * index into the curve is computed in two statements (multiply, then divide), so the divide
 * by the sector width stays a real divide; the first gain goes through a separate local.
 */
void sdpr2_computeSpeakerGains(s32 vol, s32 angle, s32 idx, s32 mode, Sdpr2Info *out)
{
    s32 scale;
    s32 i;
    s32 v;
    s32 w;

    if (mode == 0) {
        scale = D_0069DB88[idx];
    } else if (mode == 1) {
        angle = (angle + 180) % 360;
        scale = D_0069DB8C[idx];
    }
    /* The original reads scale before it is set when mode is neither 0 nor 1. */

    if (angle >= 0 && angle < 30) {
        i = angle * 180;
        i = i / 30;
        out->a = D_0069CC30[i];
        if (out->a == -0x1000)
            out->a = 0;
        w = out->a;
        w = w * vol;
        w = w / 2048 * scale;
        out->a = w / 2048;
        v = D_0069CC30[180 - i];
        if (v == -0x1000)
            v = 0;
        out->c = v * vol / 2048 * scale / 2048;
    } else if (angle >= 30 && angle < 120) {
        i = (angle - 30) * 180;
        i = i / 90;
        out->c = D_0069CC30[i];
        if (out->c == -0x1000)
            out->c = 0;
        w = out->c;
        w = w * vol;
        w = w / 2048 * scale;
        out->c = w / 2048;
        v = D_0069CC30[180 - i];
        if (v == -0x1000)
            v = 0;
        out->e = v * vol / 2048 * scale / 2048;
    } else if (angle >= 120 && angle < 240) {
        i = (angle - 120) * 180;
        i = i / 120;
        out->e = D_0069CC30[i];
        if (out->e == -0x1000)
            out->e = 0;
        w = out->e;
        w = w * vol;
        w = w / 2048 * scale;
        out->e = w / 2048;
        v = D_0069CC30[180 - i];
        if (v == -0x1000)
            v = 0;
        out->d = v * vol / 2048 * scale / 2048;
    } else if (angle >= 240 && angle < 330) {
        i = (angle - 240) * 180;
        i = i / 90;
        out->d = D_0069CC30[i];
        if (out->d == -0x1000)
            out->d = 0;
        w = out->d;
        w = w * vol;
        w = w / 2048 * scale;
        out->d = w / 2048;
        v = D_0069CC30[180 - i];
        if (v == -0x1000)
            v = 0;
        out->b = v * vol / 2048 * scale / 2048;
    } else if (angle >= 330 && angle < 360) {
        i = (angle - 330) * 180;
        i = i / 30;
        out->b = D_0069CC30[i];
        if (out->b == -0x1000)
            out->b = 0;
        w = out->b;
        w = w * vol;
        w = w / 2048 * scale;
        out->b = w / 2048;
        v = D_0069CC30[180 - i];
        if (v == -0x1000)
            v = 0;
        out->a = v * vol / 2048 * scale / 2048;
    }
}
