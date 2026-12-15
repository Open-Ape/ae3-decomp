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
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    void *task;
    u8 pad14[8];
    u8 flag;
} Action;

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v)); /* matching device: lane write */
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

static inline v4sf Normalize(v4sf v)
{
    v4sf l;
    l = __builtin_mips5900_vmul(15, v, v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), v);
}

extern const State D_00708638;
v4sf func_003167D4(void *);
f32 func_004748AC(v4sf, v4sf);
void *func_0030C21C(Actor *, v4sf, int);
int func_003161B8(void **, int, int, int);
int func_00316174(void *, int);

int func_00578C70(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        Model *model = actor->model;
        v4sf v = func_003167D4(actor->target);
        void *task;
        void *old;
        v = __builtin_mips5900_vsub(15, v, model->pos, v);
        v = Normalize((v4sf)SetY((v4si)v, 0.0f));
        if (!(func_004748AC(model->dir, v) < 0.9f))
            goto skip;
        task = func_0030C21C(actor, v, p->flag);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        State next, copy;
        next = D_00708638;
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
        State next, copy;
        next = D_00708638;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
}
