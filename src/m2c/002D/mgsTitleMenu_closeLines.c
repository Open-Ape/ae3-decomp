#include "common.h"

/* The 16-byte stride and frame counter at offset 8 suggest a track record. */
typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void Layout_setPictureFrame(s32, int, float);
extern void Layout_setFlags(s32 *, int);

/* matching device: inline each update to retain the loop registers. */
static inline __attribute__((always_inline)) int tick(s32 *ui, Track *track) {
    /* matching device: retain the frame limit across the call. */
    register int last asm("s2") = 30;

    Layout_setPictureFrame((s32)ui, track->id, (float)track->frame);
    if (++track->frame > last) {
        track->frame = last;
        return 1;
    }
    return 0;
}

/* Lets the title and the five lines of the menu disappear after a choice, one frame per call; returns 1 when they are
 * gone. */
int mgsTitleMenu_closeLines(s32 *ui, Track *tracks)
{
    int done, i, j;
    for (i = 0; i < 2; ++i)
        tick(ui, &tracks[i]);
    for (j = 0; j < 5; ++j)
        done = tick(ui, &tracks[j + 2]);
    Layout_setFlags(ui, 8);
    return done;
}
