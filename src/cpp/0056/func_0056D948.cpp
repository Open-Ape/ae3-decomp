#include "common.h"

/* Inferred from the state transitions, the 40-byte timer and the name copies. */
struct Model;
struct Timer { Model *model; s32 rest[9]; };
struct State { s32 first, second; };
/* matching device: each state temporary occupies a separate 16-byte slot. */
struct Slot { State state; } __attribute__((aligned(16)));
struct Quads { s128 lo, hi; };
struct Name {
    /* matching device: written through a union member so the copy keeps the retail order. */
    union { s128 v[2]; char text[32]; };
    void set(const Quads &q) { v[0] = q.lo; v[1] = q.hi; }
    Name &operator=(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
        return *this;
    }
};
struct Actor { u8 pad[0x14]; Model *model; };
struct Param { u8 pad[0x40]; const Name *names; s32 count; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[0xC];
    Param *param;
    u8 pad20[0xC];
    Timer timer;
    u8 pad54[4];
    bool active, done;
};

extern "C" {
extern const State D_00707640, D_00707678;
extern const Quads D_00707690, D_007076B0, D_007076D0;
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
s32 func_00316174(Action *, s32);
void func_003103A8(Actor *, s32);
void func_003104CC(Actor *, const Name *, const Name *);
s32 func_00313A88(Timer *);
/* The first argument is the return buffer for the 40-byte timer. */
void func_003138C4(Timer *, Model *, const Name *, f32);
void func_0056E2A0(Action *);

s32 func_0056D948(Action *p, s32 flags)
{
    Slot first, copy, next;
    Actor *actor = p->actor;
    /* matching device: the first state word stays in t7 up to the shared store. */
    register s32 lo asm("t7");
    s32 hi;
    Action *self;
    /* matching device: both paths set the second call argument before they join. */
    register s32 arg asm("a1");
    if (p->done) {
        if (p->active) {
            p->timer.model = 0;
            self = p;
            arg = flags;
            first.state = D_00707640;
            __builtin_memcpy(&copy.state, &first.state, sizeof(State));
            lo = copy.state.first;
            hi = copy.state.second;
            next.state.first = lo;
            next.state.second = hi;
change:
            p->state.second = hi;
            p->state.first = lo;
            return func_00316174(self, arg);
        }
        return 2;
    }
    Timer *timer = &p->timer;
    if (!timer->model) {
        func_003103A8(actor, 2);
        Param *param = p->param;
        Timer t;
        Name name;
        if (param && param->count > 0)
            name = param->names[0];
        else
            name.set(D_00707690);
        func_003138C4(&t, actor->model, &name, 1.0f);
        *timer = t;
        name.set(D_007076B0);
        Name other;
        other.set(D_007076D0);
        func_003104CC(actor, &other, &name);
    } else if (func_00313A88(timer)) {
        p->timer.model = 0;
        self = p;
        arg = flags;
        /* matching device: keep this copy of the object apart from the one in the first path. */
        asm("" : "+r"(self));
        next.state.second = D_00707678.second;
        next.state.first = D_00707678.first;
        __builtin_memcpy(&copy.state, &next.state, sizeof(State));
        lo = copy.state.first;
        hi = copy.state.second;
        first.state.first = lo;
        first.state.second = hi;
        goto change;
    }
    func_0056E2A0(p);
    return 0;
}
}
