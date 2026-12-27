#include "common.h"

typedef struct {
    u8 pad[0x40];
    s128 pos;
} Frame;

typedef struct {
    u8 pad[0x38];
    Frame *frame;
    u8 pad3C[0x370 - 0x3C];
    u8 target[0x10];
    s32 busy;
    u8 pad384[0x6ED - 0x384];
    u8 flag;
} Actor;

extern void *navGraph_enemies;
void *NavGraph_findTriangle(void *, s128);
void NavMover_start(void *, void *, s128 *);
s32 zak_zou_Machine_dispatch(Actor *, s32);

/* After the charge, restarts navigation if needed, allows hit reactions again and requests the next strategy. */
void Elephant_RushAnimContinuation_run(s32 a0, s32 a1, Actor *self) {
    void *target = self->target;
    if (self->busy == 0) {
        void *hit = NavGraph_findTriangle(navGraph_enemies, self->frame->pos);
        if (hit != 0) {
            s128 pos = self->frame->pos;
            NavMover_start(target, hit, &pos);
        }
    }
    self->flag = 0;
    zak_zou_Machine_dispatch(self, 9);
}
