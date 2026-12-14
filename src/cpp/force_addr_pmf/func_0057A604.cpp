// func_0057A604: request-poll sibling of func_00578AF4. Creates the request at +8 on first use (0x1C bytes,
// func_0057880C); while the owner's object is not ready (func_00314B14 on +0x14) polls with empty flags and, when
// +0x20 is set, restores the object's position, rotation and +0x30 state; otherwise polls with the caller's flags
// and for flag bits 0/1 releases the owner and marks the object (+0xA1).
#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Flags {
    int v;
};
struct Target {
    u8 pad[0xA1];
    bool fA1;
};
struct Owner {
    u8 pad[0x14];
    Target *target;
};
struct X {
    int unk0;
    Owner *owner;
    Holder h;
    int arg;
    int ready;
    u8 pad18[8];
    int restore;
    u8 pad24[0xC];
    u8 state[0x40];
    u128 pos;
    u128 rot;
};
extern "C" void *_Znwj(unsigned int);
extern "C" void func_0057880C(void *, void *, int, int);
extern "C" int func_00314B14(int *);
extern "C" void func_00571E10(Flags *, bool, bool);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);
extern "C" void func_00276234(Target *, u128 *);
extern "C" void func_00276538(Target *, u128);
extern "C" void func_00275F78(Target *, void *);
extern "C" void func_0030FFD0(Owner *, int);
extern "C" int func_0057A604(X *self, int flags)
{
    Owner *owner = self->owner;
    Target *t = owner->target;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        func_0057880C(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    if (!(u8)func_00314B14(&self->ready)) {
        Flags f;
        func_00571E10(&f, 0, 0);
        if (func_003161B8(&self->h, f.v, 0, 0))
            return func_00316174(self, flags);
        if (self->restore) {
            t->fA1 = 0;
            u128 q = self->pos;
            func_00276234(t, &q);
            func_00276538(t, self->rot);
            func_00275F78(t, self->state);
        }
    } else if (func_003161B8(&self->h, flags, 0, 0)) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1)) {
            func_0030FFD0(owner, 0);
            t->fA1 = 1;
            return self->h.result;
        }
        return func_00316174(self, flags);
    }
    return 0;
}
