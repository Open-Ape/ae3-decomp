/* matching device: -fno-sched-interblock and --param max-pending-list-length=6 keep the loop delay slots. */
#include "common.h"

typedef struct {
    int id;
    int unk4;
    int frame;
    int unkC;
} Track;

extern void func_0038F028(void *, int, float);
extern void func_0038DA38(void *, int, int);

extern void func_0038F440(void *, int, float);

int func_002D1074(void *ui, Track *tracks)
{
    Track *p = tracks;
    int count = 11;
    /* matching device: keep the countdown and frame limit in separate registers. */
    __asm__("" ::: "memory");
    int done;
    do {
        int last = 15;
        func_0038F028(ui, p->id, (float)p->frame);
        if (++p->frame > last) {
            p->frame = last;
            done = 1;
        } else {
            done = 0;
        }
        func_0038DA38(ui, p->id, 8);
        ++p;
    } while (--count >= 0);
    int last = 15;
    func_0038F440(ui, tracks[12].id, (float)tracks[12].frame);
    if (++tracks[12].frame > last)
        tracks[12].frame = last;
    func_0038DA38(ui, tracks[12].id, 8);
    return done;
}
