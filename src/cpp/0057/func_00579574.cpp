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
extern "C" Obj *func_0030D0DC(void *);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_00579574(X *self, int arg)
{
    void *owner = self->owner;
    if (self->task == 0) {
        Obj *n = func_0030D0DC(owner);
        delete self->task;
        self->task = n;
    }
    return func_00316174(self->task, arg);
}
