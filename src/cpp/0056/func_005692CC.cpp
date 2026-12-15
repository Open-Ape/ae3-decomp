#include "common.h"

struct Name {
    s128 a, b;
    Name(const Name &o) { a = o.a; b = o.b; }
};
struct Obj {
    virtual ~Obj();
};
struct Body {
    u8 pad[0x40];
    u128 pos;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
};
struct X {
    int unk0;
    Owner *owner;
    u8 pad[8];
    Obj *task;
    int pad14;
    u8 *target;
    u8 pad1C[0x7C];
    u8 sub[4];
    int handle;
};
extern const Name D_00706FB0;
extern "C" void func_0016525C(void *, int);
extern "C" void func_0036252C(Name, u128, int, int, int, int, int, f32);
extern "C" void func_003622A8(int, int);
extern "C" Obj *func_0030C15C(void *, void *, f32, f32);
extern "C" int func_00316174(Obj *, int);

extern "C" int func_005692CC(X *self, int arg)
{
    Owner *owner = self->owner;
    if (self->task == 0) {
        f32 one = 1.0f;
        func_0016525C(self->sub, 1);
        u128 pos = owner->body->pos;
        func_0036252C(D_00706FB0, pos, 0x40, 0x40, 0, 0, 0, one);
        func_003622A8(self->handle, 1);
        Obj *n = func_0030C15C(owner, self->target + 0x40, one, 0.0f);
        delete self->task;
        self->task = n;
    }
    return func_00316174(self->task, arg);
}
