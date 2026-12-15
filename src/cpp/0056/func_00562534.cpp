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
extern "C" Obj *func_0030C15C(void *, Name, f32, f32);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_00562534(X *self, int arg)
{
    void *owner = self->owner;
    if (self->task == 0) {
        Obj *n = func_0030C15C(owner, D_00705740, 1.0f, 0.0f);
        delete self->task;
        self->task = n;
    }
    return func_00316174(self->task, arg);
}
