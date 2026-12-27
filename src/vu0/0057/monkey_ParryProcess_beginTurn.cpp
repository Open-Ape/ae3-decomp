#include "common.h"

/* matching device: use VU0 for the difference between the two points. */
typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the 40-byte mover copy, collision query and paired state update. */
struct State { s32 first, second; };
struct Mover { s32 words[10]; };
struct Model { u8 pad[0x40]; s128 pos; };
struct Owner {
    u8 pad[0x10];
    u8 *names;
    Model *model;
    u8 gap[0x18];
    void *scene;
};
struct Request { u8 pad[0x10]; s128 point; };
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad[8];
    Request *request;
    u8 gap[4];
    Mover mover;
    s128 point;
    u16 **triangle;
    f32 start, target;
};

extern "C" {
extern const State D_00707F18;
s128 navTriangle_followLine(void *, s128, s128, u16 ***);
s128 MonkeyGround_findOnTriangle(void *, s128, u16 **);
f32 Puppet_getAngle(Model *);
/* matching device: the matched definition takes the same quadword as an integer. */
f32 angleOfDirection(Vec);
Mover MonkeyMotion_construct(Model *, const void *, f32);
void Puppet_setContext(Model *, s32);
s32 monkeyProcess_update(Action *, s32);

/* matching device: convert the quotient to an integer and back in the FPU. */
static inline f32 Whole(f32 x)
{
    f32 n;
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(n) : "f"(x));
    return n;
}


s32 monkey_ParryProcess_beginTurn(Action *p, s32 arg)
{
    Owner *owner = p->owner;
    Model *model = owner->model;
    s128 start = model->pos;
    s128 result[2];
    p->point = navTriangle_followLine(owner->scene, start, p->request->point, &p->triangle);
    p->point = MonkeyGround_findOnTriangle(result, p->point, p->triangle);
    p->start = Puppet_getAngle(model);
    Vec dest = (Vec)p->point;
    p->target = angleOfDirection(__builtin_mips5900_vsub(15, dest, (Vec)start, dest));
    f32 d = p->target - p->start;
    f32 delta;
    if (d < 0.0f) {
        f32 n = d - 3.1415927f;
        delta = n - Whole(n / 6.2831855f) * 6.2831855f + 3.1415927f;
    } else {
        f32 n = d + 3.1415927f;
        delta = n - Whole(n / 6.2831855f) * 6.2831855f - 3.1415927f;
    }
    p->target = p->start + delta;
    Mover *m = &p->mover;
    u8 *base = owner->names;
    Mover next = MonkeyMotion_construct(model, delta > 0.0f ? base + 0x180 : base + 0x160, 0.33f);
    *m = next;
    Puppet_setContext(model, 11);
    State state, copy;
    state = D_00707F18;
    p->state = state;
    copy = state;
    return monkeyProcess_update(p, arg);
}
}
