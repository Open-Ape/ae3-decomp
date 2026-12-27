#include "common.h"

struct State { int first, second; };
struct Name {
    s128 a, b;
};
struct Obj { virtual ~Obj(); };
struct Body { u8 pad[0x40]; u128 q; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Src { u8 pad[0x20]; u128 q; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14[3];
    Src *src;
};
extern "C" const State monkey_RouteProcess_Step_ChooseNextPoint;
extern const Name D_007085D0;
extern "C" u128 MonkeyGround_findAtHeights(void *, u128, u128);
extern "C" int monkeyJump_find(const Name &);
extern "C" Obj *monkeyProcess_createJump(void *, u128, int);
extern "C" void monkeyBody_findTriangle(void *, int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step of a route for the action !immjump: the monkey jumps to the point at once, without turning first, then goes on
 * to the next one. */
extern "C" int monkey_RouteProcess_jumpImmediately(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->task) {
        char buf[32];
        Body *body = actor->body;
        Src *src = p->src;
        u128 q = MonkeyGround_findAtHeights(buf, src->q, body->q);
        Obj *n = monkeyProcess_createJump(actor, q, monkeyJump_find(Name(D_007085D0)));
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        monkeyBody_findTriangle(actor, 0);
        State copy, next;
        next = monkey_RouteProcess_Step_ChooseNextPoint;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
