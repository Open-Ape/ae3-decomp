#include "common.h"

typedef struct Tex28A {
    u8 pad0[0x10];
    u64 lo : 20;
    u64 fmt : 6;
    u64 hi : 38;
    u8 pad18[0x104];
    s32 w;
    s32 h;
} Tex28A;

typedef struct Ent28A {
    s32 pad0;
    Tex28A *tex;
    s32 extra;
    s32 padC;
} Ent28A;

typedef struct Tab28A {
    Ent28A *ents;
} Tab28A;

extern s32 D_00649DC4;
s32 func_005212E0(s32 fmt, s32 w, s32 h);


/* Buffer size for texture i, plus one when the entry has the extra flag. */
s32 func_0028A700(Tab28A **self, s32 i)
{
    Tab28A *t = *self;
    s32 w, h, r;

    if (i < 0x800) {
        u8 *e = (u8 *)t->ents + i * 16;
        Tex28A *x = ((Ent28A *)e)->tex;
        w = x->w;
        h = x->h;
    } else {
        w = 0x200;
        h = D_00649DC4;
    }
    {
        u8 *e = (u8 *)t->ents + i * 16;
        r = func_005212E0(((Ent28A *)e)->tex->fmt, w, h);
    }
    {
        u8 *e = (u8 *)t->ents + i * 16;
        if (((Ent28A *)e)->extra) {
            r++;
        }
    }
    return r;
}
