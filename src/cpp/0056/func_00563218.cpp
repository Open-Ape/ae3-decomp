#include "common.h"

struct Name {
    s128 a, b;
    Name(const Name &o) { *this = o; }
};
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
};
struct X {
    int unk0;
    void *owner;
    u8 pad[8];
    Holder h;
};
extern const Name D_007060D0;
extern const Name D_007060F0;
extern "C" void func_0031040C(void *, Name);
extern "C" Obj *func_0030C15C(void *, Name, f32, f32);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);

extern "C" int func_00563218(X *self, int arg)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        func_0031040C(owner, D_007060D0);
        Obj *n = func_0030C15C(owner, D_007060F0, 1.0f, 0.0f);
        delete self->h.p;
        self->h.p = n;
    }
    if (func_003161B8(&self->h, arg, 0, 0))
        return func_00316174(self, arg);
    return 0;
}
