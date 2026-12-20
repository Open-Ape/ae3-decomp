#include "common.h"

/* Inferred from the state transitions, 40-byte timer and indexed name copies. */
struct Model;
/* Only the model is read here. The remaining 36 bytes are copied as a unit. */
struct Timer {
    Model *model;
    union {
        struct { f32 markers[6]; s32 count; f32 speed, inverse; } active;
        u8 bytes[0x24];
    };
};
struct State { s32 first, second; };
/* matching device: each state temporary occupies a separate 16-byte slot. */
struct Slot { State state; } __attribute__((aligned(16)));
struct Name {
    s128 v[2];
    Name &operator=(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
        return *this;
    }
};
struct Actor { u8 pad[0x14]; Model *model; u8 pad18[8]; void *source; };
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

extern const Name D_00707700;
extern "C" {
extern const State D_00707640, D_00707638, D_007076F8;
extern u8 D_00698E48[];
s32 func_00316174(Action *, s32);
u8 func_00316814(void *);
void func_00316820(void *);
s32 func_00316808(void *);
void func_003167E0(void *, s32);
s32 func_003167B0(void *);
void func_003103A8(Actor *, s32);
void *func_0030FF80(Actor *);
s32 func_00313A88(Timer *);
s32 func_0036F508(void *, s32, s32);
/* The first argument is the return buffer for the 40-byte timer. */
void func_003138C4(Timer *, Model *, const Name *, f32);
void func_0056E2A0(Action *);

s32 func_0056DB48(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    void *source = actor->source;
    Slot first, copy, next;
    /* matching device: hold the first state word in t7 across the shared transition. */
    register s32 lo asm("t7");
    s32 hi;
    /* matching device: both transitions prepare the arguments before the shared state stores. */
    register Action *self asm("a0");
    /* matching device: carry the flags in a1 on both incoming paths. */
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
            /* matching device: complete the stack copy before assigning the state. */
            while (0) {}
change:
            p->state.second = hi;
            p->state.first = lo;
            return func_00316174(self, arg);
        }
        return 2;
    }
    if (func_00316814(source)) {
        func_00316820(source);
        if (func_00316808(source) >= 3)
            func_003167E0(source, 0);
    }
    if (!func_003167B0(source)) {
        p->timer.model = 0;
        next.state = D_00707638;
        __builtin_memcpy(&copy.state, &next.state, sizeof(State));
        p->state.first = copy.state.first;
        first.state.first = copy.state.first;
        p->state.second = copy.state.second;
        first.state.second = copy.state.second;
        func_003103A8(actor, 0);
        return func_00316174(p, flags);
    }
    if (func_0030FF80(actor)) {
        p->timer.model = 0;
        self = p;
        arg = flags;
        /* matching device: keep the call arguments live before entering the shared transition. */
        asm("" : "+r"(self));
        next.state.second = D_007076F8.second;
        next.state.first = D_007076F8.first;
        __builtin_memcpy(&copy.state, &next.state, sizeof(State));
        lo = copy.state.first;
        hi = copy.state.second;
        first.state.first = lo;
        first.state.second = hi;
        goto change;
    }

    Timer *timer = &p->timer;
    if (!timer->model || func_00313A88(timer)) {
        Param *param = p->param;
        Timer t;
        Name name;
        if (param && param->count >= 3)
            name = param->names[func_0036F508(D_00698E48, 1, 3)];
        else
            name = D_00707700;
        func_003138C4(&t, actor->model, &name, 1.0f);
        *timer = t;
    }
    func_0056E2A0(p);
    return 0;
}
}
