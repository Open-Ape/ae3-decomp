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
extern const State D_007055E0;
extern const State D_007055E8;
extern "C" Obj *func_0030D124(void *, int);
extern "C" int func_0031773C(void *);
extern "C" int func_003161B8(Holder *, int, int, int);
extern "C" int func_00316174(Action *, int);

extern "C" int func_0056181C(Action *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0)
    {
        Obj *n = func_0030D124(owner, 0);
        delete self->h.p;
        self->h.p = n;
    }
    int mode = func_0031773C(owner);
    int r;
    if (func_003161B8(&self->h, flags, 0, mode))
    {
        State *st = &self->state;
        State next, copy;
        int x, y;
        if (mode) {
            x = D_007055E8.first;
            y = D_007055E8.second;
        } else {
            x = D_007055E0.first;
            y = D_007055E0.second;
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
        r = func_00316174(self, flags);
    }
    else
    {
        r = 0;
    }
    return r;
}
