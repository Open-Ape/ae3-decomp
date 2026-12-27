/* matching device: --param max-pending-list-length=7 limits reordering of the state copies. */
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
/* Field layout inferred from the owner, state and task accesses. */
struct Action {
    int unk0;
    void *owner;
    State state;
    Holder h;
};
extern const State monkey_CalmProcess_Step_Idle;
extern const State D_007055E8;
extern "C" Obj *monkeyProcess_createLookAround(void *, int);
extern "C" int monkeyBody_seesFriend(void *);
extern "C" int monkeyTask_update(Holder *, int, int, int);
extern "C" int monkeyProcess_update(Action *, int);

/* Lets a suspicious monkey look around and then idle again, or cheer if it sees a friend. */
extern "C" int monkey_CalmProcess_lookAround(Action *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0)
    {
        Obj *n = monkeyProcess_createLookAround(owner, 0);
        delete self->h.p;
        self->h.p = n;
    }
    int mode = monkeyBody_seesFriend(owner);
    int r;
    if (monkeyTask_update(&self->h, flags, 0, mode))
    {
        State *st = &self->state;
        State next, copy;
        int x, y;
        if (mode) {
            x = D_007055E8.first;
            y = D_007055E8.second;
        } else {
            x = monkey_CalmProcess_Step_Idle.first;
            y = monkey_CalmProcess_Step_Idle.second;
        }
        next.first = x;
        next.second = y;
        /* matching device: materialize the selected pair before making its copy. */
        asm("" : "+m"(next));
        int low = next.first, high = next.second;
        /* matching device: keep the high state store ahead of the temporary. */
        *(volatile int *)&st->second = high;
        /* matching device: issue the two stack stores independently. */
        asm("sw %1,%0" : "=m"(copy.first) : "r"(low));
        asm("sw %1,%0" : "=m"(copy.second) : "r"(high));
        st->first = low;
        r = monkeyProcess_update(self, flags);
    }
    else
    {
        r = 0;
    }
    return r;
}
