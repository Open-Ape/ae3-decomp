#include "common.h"

struct Group;

struct Track {
    s32 id;
    s32 x4;
    s32 frame;
    s32 xC;
};

extern "C" void Layout_setPictureFrame(Group *, s32, f32) throw();

struct Pair {
    Track a;
    Track b;
};

/* Lets the radio frequency and its line disappear, one frame per call; returns 1 when they are gone. */
extern "C" s32 mgsCodecScreen_closeFrequency(Group *g, Pair *p)
{
    {
        s32 last = 16;
        /* matching device: empty asm hides the repeated limit from CSE */
        __asm__("" : "+r"(last));
        Layout_setPictureFrame(g, p->a.id, (f32)p->a.frame);
        if (++p->a.frame > last)
            p->a.frame = last;
    }
    {
        s32 last = 16;
        Layout_setPictureFrame(g, p->b.id, (f32)p->b.frame);
        if (++p->b.frame > last) {
            p->b.frame = last;
            return 1;
        }
        return 0;
    }
}
