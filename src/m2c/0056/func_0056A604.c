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
    u8 pad0[0x10];
    Task *task;
    u8 pad14[0xC];
    s128 param;
    _Bool active;
} Obj;

s32 func_0056A604(Obj *self, s32 unused, s128 *p)
{
    s32 r;
    if (self->task != NULL) {
        r = self->task->vt->poll(self->task);
    } else {
        r = 0;
    }
    if (r == 0) {
        self->param = *p;
        self->active = 1;
        r = 1;
    }
    return r;
}
