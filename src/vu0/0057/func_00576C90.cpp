#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector distance calculation. */
typedef float Vec __attribute__((vector_size(16)));
struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Target {
    u8 pad[0x20];
    u128 pos;
    Vec point;
    u8 pad40[0x18];
    int flags;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14;
    u8 mode;
    Target **selected;
    Target *target;
};
extern "C" {
extern const State D_00708300, D_00708308;
int func_00579B74(Action *);
u128 func_00312CB8(void *, u128);
Obj *func_0031622C(Actor *, u128, int, int);
f32 func_004748AC(Vec, Vec);
int func_003161B8(Obj **, int, int, int);
int func_00316174(Action *, int);

int func_00576C90(Action *p, int arg)
{
    Obj **task = &p->task;
    Actor *actor = p->actor;
    State next, copy;
    if (!*task) {
        Target *t = p->target;
        if (!t) {
            *p->selected = 0;
            return 2;
        }
        if (t->flags & 0x10)
            *p->selected = t;
        if (func_00579B74(p)) {
            next = D_00708300;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            return func_00316174(p, arg);
        }
        u128 pos = p->actor->body->pos;
        s128 buf[2];
        Vec point = (Vec)func_00312CB8(buf, p->target->pos);
        Vec d = __builtin_mips5900_vsub(15, (Vec)pos, point, point);
        int near = __builtin_sqrtf(func_004748AC(d, d)) < 0.1f;
        if (near & 0xFF)
            goto advance;
        Obj *n = func_0031622C(actor, p->target->pos, 0, p->mode);
        delete *task;
        *task = n;
    }
    if (func_003161B8(task, arg, 0, 0)) {
advance:
        copy = D_00708308;
        p->state.first = copy.first;
        next.first = copy.first;
        p->state.second = copy.second;
        next.second = copy.second;
        return func_00316174(p, arg);
    }
    return 0;
}
}
