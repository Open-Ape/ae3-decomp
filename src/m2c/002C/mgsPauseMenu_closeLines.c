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
    /* matching device: reuse the loop counter register for the frame limit. */
    register int last asm("s1") = 23;
    __asm__("" : "+r"(last));
    Layout_setPictureFrame(ui, track->id, (float)track->frame);
    if (++track->frame > last) {
        track->frame = last;
        return 1;
    }
    return 0;
}

static inline int advancePairs(void *ui, Track *tracks) {
    int i, done;
    /* matching device: retain the counter in the first pair of tracks. */
    register int count asm("s1") = 1;
    Track *p = tracks;
    __asm__("" : "+r"(count));
    do {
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

/* Lets the four lines of the pause menu disappear, one frame per call; returns 1 when they are gone. */
int mgsPauseMenu_closeLines(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}
