/* matching device: limit pending memory operations to seven for scheduling. */
#include "common.h"

typedef struct { int first, second; } State;
typedef struct Obj Obj;
typedef struct { u8 pad[0x4C]; f32 speed; u8 pad50; u8 busy; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    Obj *task;
    int pad14;
    void *a18;
} Action;
extern const State D_00707AD8;
extern const State D_00707AE8;
void *func_0030E188(void *, void *);
void func_00311318(void *, u8);
void func_00310650(void *);
int func_003161B8(void *, int, u8, u8);
int func_00316174(void *, int);

int func_0056F120(Action *p, int arg)
{
    Actor *actor = p->actor;
    State next, copy;
    if (!p->task) {
        Obj *n = func_0030E188(actor, p->a18);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = n;
    }
    if (func_003161B8(&p->task, arg, 0, 0)) {
        func_00311318(p->a18, 0);
        if (actor->busy) {
            func_00310650(actor);
            return 2;
        }
        {
            State *s = &p->state;
            if (p->actor->speed == 0.0f)
                copy = D_00707AE8;
            else
                copy = D_00707AD8;
            next = copy;
            s->first = next.first;
            copy.first = next.first;
            s->second = next.second;
            copy.second = next.second;
        }
        return func_00316174(p, arg);
    }
    return 0;
}
