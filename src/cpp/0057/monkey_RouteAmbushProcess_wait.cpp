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
extern "C" void monkey_RouteMotionProcess_construct(void *, void *, int, int);
extern "C" int senses_seesEnemy(void *);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(X *, int);

/* First step of !ambush: repeats the motions of the point until the monkey sees an enemy. */
extern "C" int monkey_RouteAmbushProcess_wait(X *self, int flags)
{
    Owner *owner = self->owner;
    if (self->h.p == 0) {
        void *n = _Znwj(0x1C);
        monkey_RouteMotionProcess_construct(n, owner, self->arg, 1);
        delete self->h.p;
        self->h.p = (Obj *)n;
    }
    int b = senses_seesEnemy(owner->sub);
    int r;
    if (monkeyTask_update(&self->h, flags, 0, b)) {
        if (b) {
            State copy, next;
            next = D_007086B8;
            self->state.first = next.first;
            copy.first = next.first;
            self->state.second = next.second;
            copy.second = next.second;
        }
        r = monkeyProcess_update(self, flags);
    } else {
        r = 0;
    }
    return r;
}
