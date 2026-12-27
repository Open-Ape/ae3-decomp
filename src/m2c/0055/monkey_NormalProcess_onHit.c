#include "common.h"

typedef struct Task Task;
typedef struct {
    void *f0;
    void *f4;
    s32 (*poll)(Task *);
} TaskVtbl;
struct Task {
    TaskVtbl *vt;
};

typedef struct {
    s128 v[5];
} Params;

typedef struct {
    u8 pad0[0x28];
    Task *task;
    u8 pad2C[6];
    u8 active;
    u8 pad33[0xD];
    Params params;
    s32 busy;
} Obj;

/* Takes a hit that the running process leaves undecided and stores it, so that the monkey is stunned in the next
 * update; not while it parries. */
s32 monkey_NormalProcess_onHit(Obj *self, s32 unused, Params *p)
{
    s32 r;
    if (self->task != NULL) {
        r = self->task->vt->poll(self->task);
    } else {
        r = 0;
    }
    if (!self->active && self->busy == 0 && r == 0) {
        self->params.v[0] = p->v[0];
        self->active = 1;
        self->params.v[1] = p->v[1];
        self->params.v[2] = p->v[2];
        self->params.v[3] = p->v[3];
        self->params.v[4] = p->v[4];
        r = 1;
    }
    return r;
}
