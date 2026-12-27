#include "common.h"

typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void Layout_setPictureFrame(void *, int, float);
extern void Layout_setPictureFlags(void *, int, int);

static inline int tick(void *ui, Track *track) {
    /* matching device: keep the frame limit live in s1 across the call. */
    register int last asm("s1") = 13;
    __asm__("" : "+r"(last));
    Layout_setPictureFrame(ui, track->id, (float)track->frame);
    if (++track->frame > last) {
        track->frame = last;
        return 1;
    }
    return 0;
}

/* matching device: inline the pair loop in the caller. */
static inline __attribute__((always_inline)) int advancePairs(void *ui, Track *tracks) {
    int i, done;
    /* matching device: retain the counter in the first pair of tracks. */
    register int count asm("s2") = 1;
    Track *p = tracks;
    __asm__("" : "+r"(count));
    do {
        /* matching device: use the same frame-limit register as tick. */
        register int limit asm("s1") = 13;
        __asm__("" : "+r"(limit));
        Layout_setPictureFrame(ui, p->id, (float)p->frame);
        if (++p->frame > limit)
            p->frame = limit;
        Layout_setPictureFrame(ui, p[14].id, (float)p[14].frame);
        if (++p[14].frame > limit)
            p[14].frame = limit;
        Layout_setPictureFlags(ui, p->id, 8);
        Layout_setPictureFlags(ui, p[14].id, 8);
        ++p;
    } while (--count >= 0);
    for (i = 0; i < 4; ++i) {
        done = tick(ui, &tracks[2 + 2 * i]);
        tick(ui, &tracks[2 + 2 * i + 1]);
        Layout_setPictureFlags(ui, tracks[2 + 2 * i].id, 8);
        Layout_setPictureFlags(ui, tracks[2 + 2 * i + 1].id, 8);
    }
    return done;
}

/* Lets the pause menu appear, one frame per call; returns 1 when all pictures have arrived. */
int mgsPauseMenu_openLines(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}
