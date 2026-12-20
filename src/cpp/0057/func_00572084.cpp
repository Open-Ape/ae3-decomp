#include "common.h"

/* Layout inferred from the pending request and the two interpolation endpoints. */
struct State { s32 lo, hi; };
struct Model { u8 pad[0x11D]; bool flag; };
struct Owner { u8 pad[0x14]; Model *model; };
struct Request { s32 pad[2]; s32 value; };
struct Timer { u8 data[0x44]; };
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad[8];
    Request *request;
    s32 value;
    Timer timer;
    f32 start, end;
};

extern "C" {
void func_00276308(Model *);
void func_00276598(Model *, f32);
s32 func_00313A88(Timer *);
f32 func_00313B20(Timer *);
f32 func_00313B4C(Timer *);
s32 func_00316174(Action *, s32);
f32 func_0036DBF4(f32);
extern const State D_00707F30;

s32 func_00572084(Action *p, s32 arg)
{
    Timer *timer = &p->timer;
    /* matching device: keep the consumed request in t6. */
    register s32 value asm("t6") = p->request->value;
    asm("" : "+r"(value));
    p->request->value = 0;
    p->value = value;
    if (value) {
        func_00276308(p->owner->model);
        State copy, next;
        next = D_00707F30;
        p->state.lo = next.lo;
        copy.lo = next.lo;
        p->state.hi = next.hi;
        copy.hi = next.hi;
        return func_00316174(p, arg);
    }
    f32 elapsed = func_00313B20(timer);
    f32 t = elapsed / func_00313B4C(timer);
    f32 start = p->start;
    t = t <? 1.0f;
    f32 end;
    /* matching device: load the endpoint after the clamp and before reusing f0 for pi. */
    asm("lwc1 %0,%1" : "=f"(end) : "m"(p->end), "f"(t) : "$f0");
    f32 weight = (1.0f - func_0036DBF4(t * 3.1415927f)) * 0.5f;
    func_00276598(p->owner->model, start * (1.0f - weight) + end * weight);
    if (func_00313A88(timer))
        p->owner->model->flag = true;
    return 0;
}
}
