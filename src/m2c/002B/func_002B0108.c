/* Eases the level at 8 toward a target derived from v (1 above 0.8, 0 below 0.2, linear in between):
   half the gap when rising, 0.8 of it when falling; marks the object dirty. */
#include "common.h"

typedef struct Fader {
    u8 pad[8];
    f32 level;
    u8 padC[8];
    u8 dirty;
} Fader;

void func_002B0108(Fader *f, f32 v)
{
    f32 cur;
    if (v >= 0.8f)
        v = 1.0f;
    else if (v <= 0.2f)
        v = 0.0f;
    else {
        v -= 0.2f;
        v *= 1.666f;
    }
    cur = f->level;
    if (cur < v)
        f->level = cur + (v - cur) * 0.5f;
    else if (v < cur)
        f->level = cur - (cur - v) * 0.8f;
    f->dirty = 1;
}
