// monkey_GoToProcess_update: request-poll sibling of monkey_BlowupProcess_update. Needs the owner's target (+0x30) and the object at +0x20;
// on first use builds a 0x14-byte path object (AreaPath_construct) into the owned pointer at +0x28 and starts the request
// at +8 through monkeyProcess_createWalkTo; then polls it through monkeyTask_update and returns 2 or monkeyProcess_update's result.
#include "common.h"

struct Obj {
    virtual ~Obj();
};
struct Holder {
    Obj *p;
    int result;
};
struct Path {
    u8 pad[0x14];
};
struct Body {
    u8 pad[0x40];
    u128 pos;
};
struct Owner {
    u8 pad[0x14];
    Body *body;
    u8 pad18[0x14];
    int arg2C;
    int target;
};
struct X {
    int unk0;
    Owner *owner;
    Holder h;
    u128 q;
    int target;
    bool once;
    u8 mode;
    Path *path;
};
extern "C" void *_Znwj(unsigned int);
extern "C" void _ZdlPv(void *);
extern "C" u128 NavTriangle_getCentre(int);
extern "C" void AreaPath_construct(void *, int, u128, int, u128, int, float);
extern "C" void AreaPath_destruct(Path *);
extern "C" Obj *monkeyProcess_createWalkTo(Owner *, Path *, u128, int);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);
extern "C" int monkey_GoToProcess_update(X *self, int flags)
{
    Owner *owner = self->owner;
    int target = owner->target;
    if (target) {
        if (self->target == 0)
            return 0;
        if (self->h.p == 0) {
            if ((flags & 1) == 1 || ((flags >> 1) & 1))
                return 1;
            if (self->once && target == self->target)
                return 2;
            Path *n = (Path *)_Znwj(0x14);
            u128 pos = owner->body->pos;
            int arg = owner->arg2C;
            AreaPath_construct(n, target, pos, arg, NavTriangle_getCentre(self->target), 1, 100.0f);
            Path *old = self->path;
            if (n != old) {
                if (old) {
                    AreaPath_destruct(old);
                    _ZdlPv(old);
                }
                self->path = n;
            }
            Path *path = self->path;
            Obj *r = monkeyProcess_createWalkTo(owner, path, self->q, self->mode);
            delete self->h.p;
            self->h.p = r;
        }
        if (monkeyTask_update(&self->h, flags, 0, 0)) {
            if (self->h.result == 2)
                return 2;
            return monkeyProcess_update(self, flags);
        }
    }
    return 0;
}
