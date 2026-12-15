#include "common.h"

typedef struct Slots {
    u8 pad[0x3C];
    s32 slot[2];
} Slots;

typedef struct Inner {
    u8 pad[4];
    Slots *slots;
} Inner;

typedef struct Part {
    u8 pad[0x40];
    Inner *inner;
} Part;

typedef struct Obj {
    u8 pad[4];
    Part *part;
} Obj;

extern s32 func_00350988(Obj *);

s32 func_0033005C(Obj *o)
{
    s32 n;
    s32 i;

    if (func_00350988(o) != 3)
        return 0;
    n = 0;
    {
        s32 *p = o->part->inner->slots->slot;
        for (i = 0; i < 2; i++)
            n += p[i] != 0;
    }
    return n;
}
