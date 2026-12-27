#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct X {
    int unk0;
    void *owner;
    u8 pad[8];
    Obj *task;
    u8 pad2[0xC];
    int a20;
    int a24;
};
extern "C" Obj *monkeyProcess_createNormal(void *, int, int, int, int);
extern "C" int monkeyProcess_update(Obj *, int);

/* Last step after the fall: the monkey behaves like a normal one with its idle and escape paths. */
extern "C" int monkey_RopeProcess_actNormally(X *self, int arg)
{
    if (self->task == 0) {
        Obj *n = monkeyProcess_createNormal(self->owner, 0, self->a20, self->a24, 0);
        delete self->task;
        self->task = n;
    }
    return monkeyProcess_update(self->task, arg);
}
