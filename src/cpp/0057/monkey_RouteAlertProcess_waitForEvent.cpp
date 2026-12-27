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
extern "C" void monkey_RouteMotionProcess_construct(void *, void *, int, int);
extern "C" void *monkeyBody_getEvent(Owner *);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);

/* Second step of !alert: plays the motions of the point until an action such as an attack is possible; ends if none
 * was before they are over. */
extern "C" int monkey_RouteAlertProcess_waitForEvent(X *self, int flags)
{
    Owner *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        monkey_RouteMotionProcess_construct(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    void *found = monkeyBody_getEvent(owner);
    self->found = found;
    int r;
    if (monkeyTask_update(&self->h, flags, 0, found != 0)) {
        if (self->found) {
            State copy, next;
            next = D_00708648;
            self->state.first = next.first;
            copy.first = next.first;
            self->state.second = next.second;
            copy.second = next.second;
            r = monkeyProcess_update(self, flags);
        } else {
            r = 2;
        }
    } else {
        r = 0;
    }
    return r;
}
