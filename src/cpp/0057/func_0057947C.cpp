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
struct Owner {
    u8 pad[0x20];
    void *sub;
};
struct X {
    int unk0;
    Owner *owner;
    State state;
    Holder h;
    int pad14;
    int arg;
};
extern const State D_007086B8;
extern "C" void *_Znwj(unsigned int);
extern "C" void func_0057880C(void *, void *, int, int);
extern "C" int func_003167BC(void *);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);

extern "C" int func_0057947C(X *self, int flags)
{
    Owner *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        func_0057880C(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    int b = func_003167BC(owner->sub);
    int r;
    if (func_003161B8(&self->h, flags, 0, b)) {
        if (b) {
            State copy, next;
            next = D_007086B8;
            self->state.first = next.first;
            copy.first = next.first;
            self->state.second = next.second;
            copy.second = next.second;
        }
        r = func_00316174(self, flags);
    } else {
        r = 0;
    }
    return r;
}
