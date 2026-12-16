#include "common.h"

typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void func_0038F028(void *, int, float);
extern void func_0038DA38(void *, int, int);

static inline int tick(void *ui, Track *track) {
    /* matching device: reuse the loop counter register for the frame limit. */
    register int last asm("s1") = 23;
    __asm__("" : "+r"(last));
    func_0038F028(ui, track->id, (float)track->frame);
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
        func_0038DA38(ui, p->id, 8);
        func_0038DA38(ui, p[14].id, 8);
        ++p;
    } while (--count >= 0);
    for (i = 0; i < 4; ++i) {
        done = tick(ui, &tracks[2 + 2 * i]);
        tick(ui, &tracks[2 + 2 * i + 1]);
        func_0038DA38(ui, tracks[2 + 2 * i].id, 8);
        func_0038DA38(ui, tracks[2 + 2 * i + 1].id, 8);
    }
    return done;
}

int func_002CAE78(void *ui, Track *tracks) {
    return advancePairs(ui, tracks);
}
