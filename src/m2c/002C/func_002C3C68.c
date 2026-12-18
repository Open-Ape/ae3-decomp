/* The three shifted fields appear to be colour components. The handle names
 * follow the calls that consume them. */
#include "common.h"

typedef struct Fade {
    u8 active;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 r;
    s32 g;
    s32 b;
    s32 step;
    s32 time;
    s32 h24;
    s32 h28;
    s32 h2C;
} Fade;

void func_002C3B78(s32 h);
void func_002C3A58(s32 color);
void func_002C3BC8(s32 h);
void func_002C3C18(s32 h);

void func_002C3C68(Fade *f)
{
    if (f->active) {
        u32 red = (u32)f->r << 8;
        u32 blue = (u32)f->b << 24;
        u32 green = (u32)f->g << 16;
        blue |= 10;
        u32 color = (blue | red) | green;

        f->time = 0;
        f->step = 10;
        func_002C3B78(f->h28);
        func_002C3A58(color);
        func_002C3BC8(f->h2C);
        func_002C3C18(f->h24);
        f->active = 0;
    } else {
        f->r = 15;
        f->x4 = 0;
        f->g = 0;
        f->step = 10;
        f->b = 0;
        f->x8 = 0;
        f->xC = 0;
        f->time = 0;
        f->h28 = 0;
        f->h24 = 0;
        f->h2C = 0;
    }
}
