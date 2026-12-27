#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

/* Provisional action layouts. The EE compiler keeps both stack copies of the next state. */
typedef struct { int first, second; } State;
typedef struct {
    u8 pad[0x40];
    v4sf pos;
    v4sf dir;
} Model;
typedef struct {
    u8 pad[0x14];
    Model *model;
    u8 pad18[8];
    void *target;
} Actor;
typedef struct { u8 pad[0xF4]; f32 range; } Param;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    void *task;
    u8 pad14[4];
    Param *param;
} Action;

extern const State D_00706F18;
v4sf senses_getTarget(void *);
f32 angleOfDirection(v4sf);
f32 Puppet_getAngle(Model *);
f32 monkey_wrapAngle(f32);
void *monkeyProcess_createTurn(Actor *, v4sf, int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

int monkey_FlameProcess_turn(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        Model *model = actor->model;
        v4sf v = senses_getTarget(actor->target);
        void *task;
        void *old;
        f32 a, d;
        {
            register v4sf e asm("vf1") = v; /* matching device: register pin */
            v4sf d = __builtin_mips5900_vsub(15, e, model->pos, e);
            a = angleOfDirection(d);
        }
        d = monkey_wrapAngle(a - Puppet_getAngle(model));
        __asm__("abs.s %0,%1" : "=f"(d) : "f"(d)); /* matching device: abs.s helper */
        if (!(p->param->range * 0.0174532905f * 0.5f < d))
            goto skip;
        v = senses_getTarget(actor->target);
        v = __builtin_mips5900_vsub(15, v, actor->model->pos, v);
        task = monkeyProcess_createTurn(actor, v, 1);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00706F18;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    __asm__ volatile("" ::: "memory"); /* matching device: barrier keeps the two transition paths apart */
    return 0;
skip:
    {
        State copy, next;
        next = D_00706F18;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
}
