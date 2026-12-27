/* matching device: -fno-cse-skip-blocks for the retail instruction order. */
#include "common.h"

typedef struct { s32 id, pad, frame, unk; } Entry;
void Layout_setFlags(void *, s32);
void Layout_setPictureFrame(s32, s32, f32);

/* Lets the main picture of the radio with its level meter unfold, one frame per call; returns 1 when it is open. */
s32 mgsCodecScreen_openMain(s32 owner, Entry *entries)
{
    Entry *p;
    s32 count, done, limit, next;

    p = entries;
    count = 2;
    do {
        limit = 8;
        Layout_setPictureFrame(owner, p[0].id, (f32)p[0].frame);
        next = ++p[0].frame;
        if (limit < next) {
            p[0].frame = limit;
        }
        p++;
    } while (--count >= 0);

    p = entries;
    count = 5;
    do {
        limit = 8;
        Layout_setPictureFrame(owner, p[3].id, (f32)p[3].frame);
        next = ++p[3].frame;
        if (limit < next) {
            p[3].frame = limit;
        }
        p++;
    } while (--count >= 0);

    p = entries;
    count = 4;
    do {
        limit = 8;
        Layout_setPictureFrame(owner, p[9].id, (f32)p[9].frame);
        next = ++p[9].frame;
        if (limit < next) {
            p[9].frame = limit;
        }
        p++;
    } while (--count >= 0);
    /* matching device: keep the owner in s1 for the last call. */
    register s32 saved asm("s1") = owner;
    s32 lastLimit = 8;
    /* matching device: retain the limit in a register for the final clamp. */
    __asm__("" : "+r"(lastLimit));
    Layout_setPictureFrame(owner, entries[14].id, (f32)entries[14].frame);
    next = ++entries[14].frame;
    if (lastLimit < next) {
        entries[14].frame = lastLimit;
        done = 1;
    } else {
        done = 0;
    }
    Layout_setFlags((void *)saved, 8);
    return done;
}
