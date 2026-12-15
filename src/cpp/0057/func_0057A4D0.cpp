#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Arg {
    int v;
    Arg(const Arg &o) : v(o.v) {}
};
struct X {
    int unk0;
    void *owner;
    Holder h;
    int arg;
    u8 sub[4];
};
extern "C" void *_Znwj(unsigned int);
extern "C" void func_0057880C(void *, void *, int, int);
extern "C" int func_00314B14(void *);
extern "C" Arg func_00571E10(int, int);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);

extern "C" int func_0057A4D0(X *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        func_0057880C(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    u8 b = func_00314B14(self->sub);
    int r;
    if (func_003161B8(&self->h, func_00571E10(0, 0).v, 0, b)) {
        if (b)
            r = 1;
        else
            r = func_00316174(self, flags);
    } else {
        r = 0;
    }
    return r;
}
