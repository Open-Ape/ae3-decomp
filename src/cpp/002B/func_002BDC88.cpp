#include "common.h"

struct Pair {
    s128 a, b;
    Pair() : a(0), b(0) {}
};
struct Slot {
    Pair value;
    u8 pad[0x40];
    s16 timer, index;
    u8 skip[0x2C];
    s32 x, y;
    u8 gap[8];
    s16 red, green, blue, alpha;
    u8 tail[8];
    void *resource;
};
extern "C" u8 D_00692D20[];
extern "C" int func_002BDA38(Slot *);

extern "C" void func_002BDC88(Slot *p)
{
    if (p->timer < 0) {
        p->timer = 0;
        p->resource = D_00692D20;
        p->x = 0;
        p->y = 0;
        p->red = 64;
        p->green = 128;
        p->blue = 237;
        p->alpha = 64;
    }
    if (p->timer == 0 && func_002BDA38(p) < 0) {
        p->index = -1;
        p->value = Pair();
    }
    --p->timer;
}
