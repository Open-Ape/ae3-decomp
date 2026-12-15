#include "common.h"

struct State {
    int first, second;
};
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
};
struct Owner;
struct X {
    int unk0;
    Owner *owner;
    State state;
    Holder h;
    int pad14;
    int arg;
    u8 pad1C[4];
    void *found;
};
extern const State D_00708648;
extern "C" void *_Znwj(unsigned int);
extern "C" void func_0057880C(void *, void *, int, int);
extern "C" void *func_0030FF80(Owner *);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);

extern "C" int func_00578DEC(X *self, int flags)
{
    Owner *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        func_0057880C(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    void *found = func_0030FF80(owner);
    self->found = found;
    int r;
    if (func_003161B8(&self->h, flags, 0, found != 0)) {
        if (self->found) {
            State copy, next;
            next = D_00708648;
            self->state.first = next.first;
            copy.first = next.first;
            self->state.second = next.second;
            copy.second = next.second;
            r = func_00316174(self, flags);
        } else {
            r = 2;
        }
    } else {
        r = 0;
    }
    return r;
}
