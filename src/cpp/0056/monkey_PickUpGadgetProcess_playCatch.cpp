#include "common.h"

struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct Obj {
    virtual ~Obj();
};
struct X {
    int unk0;
    void *owner;
    u8 pad[8];
    Obj *task;
};
extern const Name D_00705740;
extern "C" Obj *monkeyProcess_createMotion(void *, Name, f32, f32);
extern "C" int monkeyProcess_update(Obj *, int);

/* Last step: plays the motion in which the monkey shows the gadget it has caught, then ends. */
extern "C" int monkey_PickUpGadgetProcess_playCatch(X *self, int arg)
{
    void *owner = self->owner;
    if (self->task == 0) {
        Obj *n = monkeyProcess_createMotion(owner, D_00705740, 1.0f, 0.0f);
        delete self->task;
        self->task = n;
    }
    return monkeyProcess_update(self->task, arg);
}
