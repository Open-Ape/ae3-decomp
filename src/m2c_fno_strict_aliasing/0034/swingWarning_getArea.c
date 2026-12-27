#include "common.h"

/* The three float fields appear to describe range, angle and height. */
typedef struct {
    f32 range;
    f32 angle;
    f32 height;
} Entry;

extern s8 D_00741FC0;
extern Entry D_00741FC8[];

Entry *swingWarning_getArea(s32 index)
{
    /* matching device: -fno-strict-aliasing keeps the guard and table stores in order. */
    if (!D_00741FC0) {
        Entry *t = D_00741FC8;

        f32 longRange = 30.0f;
        f32 middleHeight = 15.0f;
        t[1].range = longRange;
        t[1].angle = 1.5707961f;
        t[1].height = middleHeight;
        t[2].range = longRange;
        t[2].angle = 1.5707961f;
        t[2].height = 20.0f;
        t[3].range = 20.0f;
        t[3].angle = 1.5707961f;
        t[3].height = 10.0f;
        t[4].range = longRange;
        t[4].angle = 3.1398468f;
        t[4].height = middleHeight;
        D_00741FC0 = 1;
    }
    return &D_00741FC8[index];
}
