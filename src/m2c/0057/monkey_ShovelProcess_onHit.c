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
    u8 pad0[0x10];
    Task *task;
    u8 pad14[0x20];
    u8 active;
    u8 pad35[0xB];
    Params params;
} Obj;

/* Answer to a hit on a shoveling monkey: unless the running process answers it, the hit counts and is stored for the
 * stun. */
s32 monkey_ShovelProcess_onHit(Obj *self, s32 unused, Params *p)
{
    s32 r;
    if (self->task != NULL) {
        r = self->task->vt->poll(self->task);
        if (r != 0) {
            return r;
        }
    }
    self->params.v[0] = p->v[0];
    self->active = 1;
    self->params.v[1] = p->v[1];
    self->params.v[2] = p->v[2];
    self->params.v[3] = p->v[3];
    self->params.v[4] = p->v[4];
    return 1;
}
