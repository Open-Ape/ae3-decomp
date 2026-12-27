#include "common.h"

struct Name {
    s128 a, b;
};
struct Obj { virtual ~Obj(); };
struct List { u8 pad[0x40]; Name *names; int count; };
struct Action {
    void *vt;
    void *actor;
    Obj *task;
    int padC;
    List *list;
    bool flag;
    int idx;
};
extern const Name D_007087F0;
extern "C" Obj *monkeyProcess_createMotion(void *, Name, f32, f32);
extern "C" int monkeyTask_update(Obj **, int, int, int);
extern "C" int monkeyProcess_update(void *, int);

/* Plays the chosen motion of the route point, or all of them one after the other, and ends after the last; without a
 * motion the monkey stands. */
extern "C" int monkey_RouteMotionProcess_update(Action *p, int arg)
{
    Obj **task = &p->task;
    void *actor = p->actor;
    int r;
    if (!*task) {
        Name nm;
        int idx = p->idx;
        if (idx < 0)
            nm = D_007087F0;
        else {
            int off = idx * sizeof(Name);
            u8 *base = (u8 *)p->list->names;
            nm = *(Name *)(off + base);
        }
        Obj *n = monkeyProcess_createMotion(actor, nm, 1.0f, 0.0f);
        delete *task;
        *task = n;
    }
    if (monkeyTask_update(task, arg, 0, 0)) {
        if (p->flag) {
            p->idx++;
            if (p->idx < p->list->count)
                r = monkeyProcess_update(p, arg);
            else
                r = 2;
        } else {
            r = 2;
        }
    } else {
        r = 0;
    }
    return r;
}
