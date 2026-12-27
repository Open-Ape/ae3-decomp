#include "common.h"

typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void Layout_setPictureFrame(void *, int, float);
extern void Layout_setPictureFlags(void *, int, int);

extern void Layout_setPictureOpacityFrame(void *, int, float);

/* Plays the opening of the list of save files, still without the numbers of the files; returns 1 when it has finished. */
int mgsSaveScreen_openList(void *ui, Track *tracks)
{
    Track *p = tracks;
    int count = 11;
    /* matching device: keep the countdown and frame limit in separate registers. */
    __asm__("" ::: "memory");
    int done;
    do {
        int last = 15;
        Layout_setPictureFrame(ui, p->id, (float)p->frame);
        if (++p->frame > last) {
            p->frame = last;
            done = 1;
        } else {
            done = 0;
        }
        Layout_setPictureFlags(ui, p->id, 8);
        ++p;
    } while (--count >= 0);
    int last = 15;
    Layout_setPictureOpacityFrame(ui, tracks[12].id, (float)tracks[12].frame);
    if (++tracks[12].frame > last)
        tracks[12].frame = last;
    Layout_setPictureFlags(ui, tracks[12].id, 8);
    return done;
}
