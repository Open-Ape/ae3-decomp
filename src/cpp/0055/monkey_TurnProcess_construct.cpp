#include "common.h"

/* Layout inferred from the state pair and the three angles following the direction. */
struct State { s32 first, second; };
struct Model;
struct Owner { u8 pad[0x14]; Model *model; u8 gap[0x28]; s32 mode; };
struct Action {
    void *vt;
    Owner *owner;
    State state;
    s32 task;
    s32 value;
    u8 gap[0x28];
    s128 direction;
    f32 start, target, delta, time;
    s32 pad;
    bool flag;
};

extern "C" {
extern u8 monkey_TurnProcess_vtable[];
extern const State D_007049F8, D_00704A00;
f32 Puppet_getAngle(Model *);
f32 angleOfDirection(s128);

/* matching device: convert the quotient to an integer and back in the FPU. */
static inline f32 Whole(f32 x)
{
    f32 n;
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(n) : "f"(x));
    return n;
}

static inline f32 Wrap(f32 d)
{
    if (d < 0.0f) {
        f32 n = d - 3.1415927f;
        return n - Whole(n / 6.2831855f) * 6.2831855f + 3.1415927f;
    } else {
        f32 n = d + 3.1415927f;
        return n - Whole(n / 6.2831855f) * 6.2831855f - 3.1415927f;
    }
}

/* matching device: absolute value in the FPU. */
static inline f32 Abs(f32 x)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef s32 (Action::*Fn)(s32);
/* matching device: the same two words read as a pointer to member function for the comparison. */
extern const Fn F_007049F8 asm("D_007049F8");
static inline bool isState(const Action *p, const Fn &f) { return *(const Fn *)&p->state == f; }

/* Prepares a turn to a direction: braking comes first, a difference below 0.14 radians needs no motion, and a swimming
 * monkey does not brake. */
void monkey_TurnProcess_construct(Action *p, Owner *owner, s128 direction, s32 flag)
{
    State copy, next;
    __builtin_memset(&copy, 0, sizeof(copy));
    p->vt = monkey_TurnProcess_vtable;
    p->owner = owner;
    p->state = copy;
    p->task = 0;
    p->value = 0;
    p->time = -1.0f;
    p->direction = direction;
    Model *model = owner->model;
    /* matching device: store the low byte without the conversion to bool, after the model is read. */
    p->flag = *(bool *)&flag;
    p->start = Puppet_getAngle(model);
    p->target = angleOfDirection(direction);
    f32 *delta = &p->delta;
    *delta = Wrap(p->target - p->start);
    if (Abs(p->delta) > 0.14f) {
        copy = D_007049F8;
        p->state = copy;
        next = copy;
    }
    if (owner->mode && isState(p, F_007049F8)) {
        next = D_00704A00;
        p->state = next;
        copy = next;
    }
}
}
