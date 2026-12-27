/* matching device: -fno-strict-aliasing preserves the instruction order. */
// monkey_MgsPatrolProcess_update: request-poll sibling of monkey_BailoutProcess_update. On first use starts the request at +8 (monkeyProcess_createGoTo with
// the quad at +0x20 when timed, else monkeyProcess_createRoute / monkeyProcess_createIdle on the entry at +0x10) and calls monkeyBody_setMood;
// a timed request counts its timer (+0x30) down by the frame step and forces flag bit 0 when it runs out. When the
// request has finished, a timed one that ended with 2 or ran out plays the D_00707D90 effect at the body and
// returns 2; otherwise returns monkeyProcess_update's result.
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
extern f32 game_pictureTime;
extern const Name D_00707D90;
extern "C" Obj *monkeyProcess_createGoTo(Owner *, u128, int, int);
extern "C" Obj *monkeyProcess_createRoute(Owner *, Entry *, int);
extern "C" Obj *monkeyProcess_createIdle(Owner *);
extern "C" void monkeyBody_setMood(Owner *, int);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);
extern "C" void effects_playAt(Out *, Name *, u128);
extern "C" int monkey_MgsPatrolProcess_update(X *self, int flags)
{
    Holder *h = &self->h;
    Owner *owner = self->owner;
    if (self->h.p == 0) {
        if ((flags & 1) == 1 || ((flags >> 1) & 1))
            return 1;
        Obj *n;
        if (self->timed)
            n = monkeyProcess_createGoTo(owner, self->q, 0, 1);
        else if (self->entry->id)
            n = monkeyProcess_createRoute(owner, self->entry, 0);
        else
            n = monkeyProcess_createIdle(owner);
        delete self->h.p;
        self->h.p = n;
        monkeyBody_setMood(owner, 0);
    } else if (self->timed) {
        self->timer -= game_pictureTime;
        if (self->timer <= 0.0f)
            flags |= 1;
    }
    if (monkeyTask_update(h, flags, 0, 0)) {
        if (self->timed && (self->h.result == 2 || self->timer <= 0.0f)) {
            Out out;
            Name name = D_00707D90;
            /* matching device: retain the second stack copy while passing the first. */
            Name copy = name;
            effects_playAt(&out, &name, owner->body->pos);
            return 2;
        }
        return monkeyProcess_update(self, flags);
    }
    return 0;
}
