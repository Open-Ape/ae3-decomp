#include "common.h"

/* Provisional task layout. The two state copies occupy separate EE stack slots. */
struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct monkey_RouteHideProcess : Obj {
    char *actor;
    int first;
    unsigned second;
    int value;
    bool flag;
    ~monkey_RouteHideProcess();
    monkey_RouteHideProcess(struct Action *p);
};
struct Action { void *vt; char *actor; State state; Obj *task; int pad; bool flag; char pad2[7]; int value; };
extern "C" const State monkey_RouteProcess_Step_ChooseNextPoint;
inline monkey_RouteHideProcess::monkey_RouteHideProcess(Action *p) { first = 0; actor = p->actor; value = p->value; flag = p->flag; second = 0; }
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Step of a route for the action !hide: the monkey jumps into a hiding place and disappears there. */
extern "C" int monkey_RouteProcess_hide(Action *p, int arg)
{
    if (!p->task) {
        monkey_RouteHideProcess *task = new monkey_RouteHideProcess(p);
        delete p->task;
        p->task = task;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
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
