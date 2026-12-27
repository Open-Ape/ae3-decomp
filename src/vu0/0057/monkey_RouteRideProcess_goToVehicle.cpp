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
Target *monkeyBody_getRide(Actor *);
Target *monkeyRide_reserveNearest(u128, Target *);
void monkeyBody_setRide(Actor *, Target *);
Obj *monkeyProcess_createGoTo(Actor *, u128, int, int);
f32 Vector_dot(Vec, Vec);
int monkeyTask_update(Obj **, int, int, int);
int monkeyProcess_update(Action *, int);

/* First step of !ride: reserves the nearest free vehicle named at the point; runs to it if the walk to the point was
 * skipped (flag 2), otherwise boards at once. */
int monkey_RouteRideProcess_goToVehicle(Action *p, int arg)
{
    Obj **task = &p->task;
    Actor *actor = p->actor;
    u128 pos = actor->body->pos;
    State next, copy;
    int r;
    if (!*task) {
        if (!monkeyBody_getRide(actor))
            monkeyBody_setRide(actor, monkeyRide_reserveNearest(pos, p->target));
        if (!monkeyBody_getRide(actor)) {
            r = 2;
            goto done;
        }
        if (!(p->target->flags & 2)) {
            next = D_007086E0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            r = monkeyProcess_update(p, arg);
            goto done;
        }
        Obj *n = monkeyProcess_createGoTo(actor, (u128)monkeyBody_getRide(actor)->point, 0, p->mode);
        delete *task;
        *task = n;
    }
    {
        Vec point = monkeyBody_getRide(actor)->point;
        Vec d = __builtin_mips5900_vsub(15, (Vec)pos, point, point);
        bool near = __builtin_sqrtf(Vector_dot(d, d)) < 45.0f;
        if (monkeyTask_update(task, arg, 0, near)) {
            copy = D_007086E0;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
            r = monkeyProcess_update(p, arg);
        } else {
            r = 0;
        }
    }
done:
    return r;
}
}
