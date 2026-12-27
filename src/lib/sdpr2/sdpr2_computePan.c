#include "common.h"

int abs(int);

typedef struct {
    s32 *x;
    s32 *y;
} SinCosTbl;

extern SinCosTbl D_0069DB80;

void sdpr2_computePan(s32 scale, s32 angle, s32 *outx, s32 *outy, s32 *signx, s32 *signy)
{
    s32 x, y;

    x = D_0069DB80.x[(angle + 90) % 720];
    y = D_0069DB80.y[(angle + 90) % 720];
    if (x < 0) {
        *signx = -1;
        x = (x != -0x1000) ? abs(x) : 0;
    } else {
        *signx = 1;
    }
    if (y < 0) {
        y = (y != -0x1000) ? abs(y) : 0;
        *signy = -1;
    } else {
        *signy = 1;
    }
    *outx = scale * x;
    *outy = scale * y;
    *outx /= 2048;
    *outy /= 2048;
}
