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
} Actor;

extern void *navGraph_enemies;
void *NavGraph_findTriangle(void *, s128);
void NavMover_start(void *, void *, s128 *);
s32 zak_zou_Machine_dispatch(Actor *, s32);

/* When the approach motion ends, restarts navigation if needed and asks the elephant to choose its next action. */
void Elephant_ApproachAnimContinuation_run(s32 a0, s32 a1, Actor *self) {
    void *target = self->target;
    if (self->busy == 0) {
        void *hit = NavGraph_findTriangle(navGraph_enemies, self->frame->pos);
        if (hit != 0) {
            s128 pos = self->frame->pos;
            NavMover_start(target, hit, &pos);
        }
    }
    zak_zou_Machine_dispatch(self, 9);
}
