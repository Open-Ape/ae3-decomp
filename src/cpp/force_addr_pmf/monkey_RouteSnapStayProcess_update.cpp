// monkey_RouteSnapStayProcess_update: request-poll sibling of monkey_RouteFreezeProcess_update. Creates the request at +8 on first use (0x1C bytes,
// monkey_RouteMotionProcess_construct); while the owner's object is not ready (TriggerWatch_isOn on +0x14) polls with empty flags and, when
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
extern "C" void monkey_RouteMotionProcess_construct(void *, void *, int, int);
extern "C" int TriggerWatch_isOn(int *);
extern "C" void monkey_StopWish_construct(Flags *, bool, bool);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);
extern "C" void Puppet_setPosition(Target *, u128 *);
extern "C" void Puppet_setDirection(Target *, u128);
extern "C" void Puppet_setMatrix(Target *, void *);
extern "C" void monkeyBody_findTriangle(Owner *, int);
extern "C" int monkey_RouteSnapStayProcess_update(X *self, int flags)
{
    Owner *owner = self->owner;
    Target *t = owner->target;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        monkey_RouteMotionProcess_construct(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    if (!(u8)TriggerWatch_isOn(&self->ready)) {
        Flags f;
        monkey_StopWish_construct(&f, 0, 0);
        if (monkeyTask_update(&self->h, f.v, 0, 0))
            return monkeyProcess_update(self, flags);
        if (self->restore) {
            t->fA1 = 0;
            u128 q = self->pos;
            Puppet_setPosition(t, &q);
            Puppet_setDirection(t, self->rot);
            Puppet_setMatrix(t, self->state);
        }
    } else if (monkeyTask_update(&self->h, flags, 0, 0)) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1)) {
            monkeyBody_findTriangle(owner, 0);
            t->fA1 = 1;
            return self->h.result;
        }
        return monkeyProcess_update(self, flags);
    }
    return 0;
}
