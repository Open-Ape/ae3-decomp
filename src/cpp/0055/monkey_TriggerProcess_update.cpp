#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Body {
    u8 pad[0x40];
    u128 a;
    u128 b;
};
struct Owner {
    u8 pad[8];
    u8 *target;
    u8 pad2[8];
    Body *body;
};
struct X {
    int unk0;
    Owner *owner;
    Obj *task;
    int pad0C;
    u8 sub[4];
    int a14;
    int a18;
    int a1C;
};
extern "C" Obj *monkeyProcess_createNormal(void *, int, int, int, int);
extern "C" int TriggerWatch_isOn(void *);
extern "C" void MonkeyEntity_create(void *, u128, u128, int, int, int, int);
extern "C" int monkeyProcess_update(Obj *, int);

/* Runs a normal monkey each frame until its trigger is on, then creates the monkey named in the profile at the same
 * place and ends. */
extern "C" int monkey_TriggerProcess_update(X *self, int arg)
{
    Obj **task = &self->task;
    Owner *owner = self->owner;
    if (*task == 0) {
        Obj *n = monkeyProcess_createNormal(owner, self->a14, self->a18, self->a1C, 0);
        delete self->task;
        self->task = n;
    }
    if ((u8)TriggerWatch_isOn(self->sub)) {
        Body *body = owner->body;
        u128 b = body->b;
        u128 a = body->a;
        MonkeyEntity_create(owner->target + 0x20, a, b, 0, 0, 0, 0);
        delete self->task;
        *task = 0;
        return 2;
    }
    return monkeyProcess_update(self->task, arg);
}
