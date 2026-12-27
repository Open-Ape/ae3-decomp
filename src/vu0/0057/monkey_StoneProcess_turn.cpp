#include "common.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; Vec pos; };
struct Actor { u8 pad[0x14]; Body *body; u8 pad18[8]; int h; u8 pad24[0x2E]; bool busy; };
struct Target { u8 pad[0x20]; u128 a; u128 b; };
static inline u8 IsZero(const Target *t)
{
    return emptyName(t->a) && emptyName(t->b);
}
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14;
    Target *target;
    int pad1C;
    Vec pos;
};
extern "C" const State D_00708F40;
extern "C" const State D_00708F48;
extern "C" Vec senses_getTarget(int);
extern "C" Obj *monkeyProcess_createTurn(void *, Vec, int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

extern "C" int monkey_StoneProcess_turn(Action *p, int arg)
{
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->task) {
        Vec v = senses_getTarget(actor->h);
        p->pos = v;
        Vec d = __builtin_mips5900_vsub(15, v, body->pos, v);
        Obj *n = monkeyProcess_createTurn(actor, d, 1);
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        actor->busy = true;
        Target *t = p->target;
        State next, copy;
        if (IsZero(t)) {
            next = D_00708F40;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else {
            copy = D_00708F48;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
