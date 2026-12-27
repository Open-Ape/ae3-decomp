#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct X {
    int unk0;
    void *owner;
    u8 pad[8];
    Obj *task;
};
extern "C" Obj *monkeyProcess_createNotice(void *);
extern "C" int monkeyProcess_update(Obj *, int);

/* Last step of !ambush: the monkey shows that it has noticed the enemy, with which the ambush ends. */
extern "C" int monkey_RouteAmbushProcess_noticeEnemy(X *self, int arg)
{
    void *owner = self->owner;
    if (self->task == 0) {
        Obj *n = monkeyProcess_createNotice(owner);
        delete self->task;
        self->task = n;
    }
    return monkeyProcess_update(self->task, arg);
}
