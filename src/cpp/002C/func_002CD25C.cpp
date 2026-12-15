#include "common.h"

struct Group;

struct Track {
    s32 id;
    s32 x4;
    s32 frame;
    s32 xC;
};

extern "C" void func_0038F028(Group *, s32, f32) throw();

struct Pair {
    Track a;
    Track b;
};

extern "C" s32 func_002CD25C(Group *g, Pair *p)
{
    {
        s32 last = 16;
        /* matching device: empty asm hides the repeated limit from CSE */
        __asm__("" : "+r"(last));
        func_0038F028(g, p->a.id, (f32)p->a.frame);
        if (++p->a.frame > last)
            p->a.frame = last;
    }
    {
        s32 last = 16;
        func_0038F028(g, p->b.id, (f32)p->b.frame);
        if (++p->b.frame > last) {
            p->b.frame = last;
            return 1;
        }
        return 0;
    }
}
