/* matching device: -fno-strict-aliasing preserves the instruction order. */
// func_005707BC: request-poll sibling of func_0055CFB0. On first use starts the request at +8 (func_0031622C with
// the quad at +0x20 when timed, else func_00316C64 / func_003162A0 on the entry at +0x10) and calls func_003103A8;
// a timed request counts its timer (+0x30) down by the frame step and forces flag bit 0 when it runs out. When the
// request has finished, a timed one that ended with 2 or ran out plays the D_00707D90 effect at the body and
// returns 2; otherwise returns func_00316174's result.
#include "common.h"

struct Name {
    s128 a, b;
    Name(const Name &o) : a(o.a), b(o.b) {}
};
struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Body {
    u8 pad[0x40];
    u128 pos;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
};
struct Entry {
    int id;
};
struct Out {
    int w[4];
};
struct X {
    int unk0;
    Owner *owner;
    Holder h;
    Entry *entry;
    bool timed;
    u8 pad15[0xB];
    u128 q;
    f32 timer;
};
extern f32 D_00635488;
extern const Name D_00707D90;
extern "C" Obj *func_0031622C(Owner *, u128, int, int);
extern "C" Obj *func_00316C64(Owner *, Entry *, int);
extern "C" Obj *func_003162A0(Owner *);
extern "C" void func_003103A8(Owner *, int);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(X *, int);
extern "C" void func_00165578(Out *, Name *, u128);
extern "C" int func_005707BC(X *self, int flags)
{
    Holder *h = &self->h;
    Owner *owner = self->owner;
    if (self->h.p == 0) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;
        Obj *n;
        if (self->timed)
            n = func_0031622C(owner, self->q, 0, 1);
        else if (self->entry->id)
            n = func_00316C64(owner, self->entry, 0);
        else
            n = func_003162A0(owner);
        delete self->h.p;
        self->h.p = n;
        func_003103A8(owner, 0);
    } else if (self->timed) {
        self->timer -= D_00635488;
        if (self->timer <= 0.0f)
            flags |= 1;
    }
    if (func_003161B8(h, flags, 0, 0)) {
        if (self->timed && (self->h.result == 2 || self->timer <= 0.0f)) {
            Out out;
            Name name = D_00707D90;
            /* matching device: retain the second stack copy while passing the first. */
            Name copy = name;
            func_00165578(&out, &name, owner->body->pos);
            return 2;
        }
        return func_00316174(self, flags);
    }
    return 0;
}
