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
extern "C" Obj *func_0030CACC(void *, int, int, int, int);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_0055F5A8(X *self, int arg)
{
    if (self->task == 0) {
        Obj *n = func_0030CACC(self->owner, 0, self->a20, self->a24, 0);
        delete self->task;
        self->task = n;
    }
    return func_00316174(self->task, arg);
}
