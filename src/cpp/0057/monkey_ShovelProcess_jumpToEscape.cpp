#include "common.h"

struct State { int first, second; };
struct Name {
    s128 a, b;
};
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int h; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    u8 pad14[0xC];
    u128 q;
    u8 pad30[0x60];
    bool started;
};
extern "C" const State monkey_ShovelProcess_Step_ActNormally;
extern const Name D_007088E0;
extern "C" int monkeyJump_find(const Name &);
extern "C" Obj *monkeyProcess_createJump(void *, u128, int);
extern "C" void monkeyBody_endMadness(void *);
extern "C" void monkeyBody_resetMentality(void *);
extern "C" void senses_reset(int, int);
extern "C" void monkeyBody_setMood(void *, int);
extern "C" void monkeyBody_findTriangle(void *, int);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Ends the madness, sets the helmet lamp to red and lets the monkey jump to the place of its escape path; after
 * landing it acts like a normal monkey. */
extern "C" int monkey_ShovelProcess_jumpToEscape(Action *p, int arg)
{
    Actor *actor = p->actor;
    if (!p->started) {
        Obj *n = monkeyProcess_createJump(actor, p->q, monkeyJump_find(Name(D_007088E0)));
        delete p->task;
        p->task = n;
        monkeyBody_endMadness(actor);
        monkeyBody_resetMentality(actor);
        senses_reset(actor->h, 1);
        monkeyBody_setMood(actor, 2);
        p->started = true;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        monkeyBody_findTriangle(actor, 0);
        State copy, next;
        next = monkey_ShovelProcess_Step_ActNormally;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
