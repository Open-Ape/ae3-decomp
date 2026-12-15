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
extern "C" Obj *func_0030CACC(void *, int, int, int, int);
extern "C" int func_00314B14(void *);
extern "C" void func_00315A0C(void *, u128, u128, int, int, int, int);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_0055D584(X *self, int arg)
{
    Obj **task = &self->task;
    Owner *owner = self->owner;
    if (*task == 0) {
        Obj *n = func_0030CACC(owner, self->a14, self->a18, self->a1C, 0);
        delete self->task;
        self->task = n;
    }
    if ((u8)func_00314B14(self->sub)) {
        Body *body = owner->body;
        u128 b = body->b;
        u128 a = body->a;
        func_00315A0C(owner->target + 0x20, a, b, 0, 0, 0, 0);
        delete self->task;
        *task = 0;
        return 2;
    }
    return func_00316174(self->task, arg);
}
