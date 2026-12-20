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
    Target *target;
    u8 mode;
};
extern "C" {
extern const State D_007086E0;
Target *func_00310380(Actor *);
Target *func_00312ADC(u128, Target *);
void func_0031038C(Actor *, Target *);
Obj *func_0031622C(Actor *, u128, int, int);
f32 func_004748AC(Vec, Vec);
int func_003161B8(Obj **, int, int, int);
int func_00316174(Action *, int);

int func_00579834(Action *p, int arg)
{
    Obj **task = &p->task;
    Actor *actor = p->actor;
    u128 pos = actor->body->pos;
    State next, copy;
    int r;
    if (!*task) {
        if (!func_00310380(actor))
            func_0031038C(actor, func_00312ADC(pos, p->target));
        if (!func_00310380(actor)) {
            r = 2;
            goto done;
        }
        if (!(p->target->flags & 2)) {
            next = D_007086E0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            r = func_00316174(p, arg);
            goto done;
        }
        Obj *n = func_0031622C(actor, (u128)func_00310380(actor)->point, 0, p->mode);
        delete *task;
        *task = n;
    }
    {
        Vec point = func_00310380(actor)->point;
        Vec d = __builtin_mips5900_vsub(15, (Vec)pos, point, point);
        bool near = __builtin_sqrtf(func_004748AC(d, d)) < 45.0f;
        if (func_003161B8(task, arg, 0, near)) {
            copy = D_007086E0;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
            r = func_00316174(p, arg);
        } else {
            r = 0;
        }
    }
done:
    return r;
}
}
