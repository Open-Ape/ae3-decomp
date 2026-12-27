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
extern "C" void monkey_RouteMotionProcess_construct(void *, void *, int, int);
extern "C" int TriggerWatch_isOn(void *);
extern "C" Arg monkey_StopWish_construct(int, int);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);

/* Repeats the motions of the point until the trigger is switched on; wishes to stop from outside do not count. */
extern "C" int monkey_RouteWaitTriggerProcess_update(X *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        monkey_RouteMotionProcess_construct(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    u8 b = TriggerWatch_isOn(self->sub);
    int r;
    if (monkeyTask_update(&self->h, monkey_StopWish_construct(0, 0).v, 0, b)) {
        if (b)
            r = 1;
        else
            r = monkeyProcess_update(self, flags);
    } else {
        r = 0;
    }
    return r;
}
