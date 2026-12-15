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
    u128 q;
    int a30;
    int pad34;
    int a38;
};
extern "C" void func_00556F3C(void *, void *, u128, int, int);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_005578E0(X *self, int arg)
{
    void *owner = self->owner;
    if (self->task == 0) {
        Obj *n = (Obj *)operator new(0x80);
        func_00556F3C(n, owner, self->q, self->a30, self->a38);
        delete self->task;
        self->task = n;
    }
    return func_00316174(self->task, arg);
}
