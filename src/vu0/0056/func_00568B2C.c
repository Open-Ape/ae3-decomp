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
v4sf func_003167D4(void *);
f32 func_00359E48(v4sf);
f32 func_00276580(Model *);
f32 func_00312588(f32);
void *func_0030C21C(Actor *, v4sf, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00568B2C(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        Model *model = actor->model;
        v4sf v = func_003167D4(actor->target);
        void *task;
        void *old;
        f32 a, d;
        {
            register v4sf e asm("vf1") = v; /* matching device: register pin */
            v4sf d = __builtin_mips5900_vsub(15, e, model->pos, e);
            a = func_00359E48(d);
        }
        d = func_00312588(a - func_00276580(model));
        __asm__("abs.s %0,%1" : "=f"(d) : "f"(d)); /* matching device: abs.s helper */
        if (!(p->param->range * 0.0174532905f * 0.5f < d))
            goto skip;
        v = func_003167D4(actor->target);
        v = __builtin_mips5900_vsub(15, v, actor->model->pos, v);
        task = func_0030C21C(actor, v, 1);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State copy, next;
        next = D_00706F18;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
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
        return func_00316174(p, arg);
    }
}
