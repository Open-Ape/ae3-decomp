#include "common.h"

/* Offsets inferred from the animation clock, model flag and state change. */
struct State { s32 lo, hi; };
struct Name { u128 a, b; };
struct Info { f32 duration; u8 pad[0x2C]; };
struct Model { u8 pad[0x11D]; bool flag; };
struct Data { u8 pad[0x348]; f32 delay; };
struct Actor {
    u8 pad[8];
    Data *data;
    u8 pad0C[8];
    Model *model;
    u8 pad18[8];
    s32 h;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    bool done;
    f32 elapsed, duration, length;
};

extern "C" {
extern const f32 D_00705594, D_00705598;
extern const State D_00705568;
extern f32 D_00635488;
Name func_00562868(Action *);
s32 func_00276B68(Model *, const Name *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
void func_00313D6C(Info *, const Name *);
s32 func_00316814(s32);
void func_00316820(s32);
s32 func_00316174(Action *, s32);

s32 func_00560F1C(Action *p, s32 arg)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    s32 h = actor->h;
    Data *data = actor->data;
    if (p->elapsed < 0.0f) {
        Name name = func_00562868(p);
        if (func_00276B68(model, &name, 0, 0, 0.0f))
            func_002767F4(model);
        p->length = func_002773D4(model, 0, 0);
        Info info;
        func_00313D6C(&info, &name);
        p->duration = info.duration;
        p->elapsed = 0.0f;
    } else {
        p->elapsed += D_00635488;
    }
    if (p->elapsed < p->duration)
        return 0;
    if (p->elapsed < p->duration + data->delay) {
        model->flag = true;
        if ((arg & 1) == 1)
            p->elapsed = p->duration + data->delay;
        return 0;
    }
    /* matching device: form the address of 0.5f in t5 for the midpoint test. */
    register const f32 *half asm("t5") = &D_00705594;
    asm("" : "+r"(half));
    if (p->elapsed < (p->length + p->duration) * *half + data->delay) {
        model->flag = false;
        if (func_00316814(h))
            func_00316820(h);
        return 0;
    }
    if (p->elapsed < p->length + data->delay)
        return 0;
    if ((arg & 1) == 1)
        return 1;
    if (p->done)
        return 2;
    if (func_00316814(h)) {
        State copy, next;
        /* matching device: reuse t5 for -1.0f and load it after both state copies. */
        register const f32 *reset asm("t5") = &D_00705598;
        next = D_00705568;
        copy = next;
        p->state.lo = next.lo;
        asm("" : "+r"(reset) : "m"(copy));
        p->elapsed = *reset;
        p->state.hi = next.hi;
        return func_00316174(p, arg);
    }
    return 2;
}
}
