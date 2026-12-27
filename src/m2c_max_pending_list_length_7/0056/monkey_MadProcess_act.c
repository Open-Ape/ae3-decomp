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
void *monkeyProcess_createEvent(void *, void *);
void monkeyEvent_restart(void *, u8);
void monkeyBody_endMadness(void *);
int monkeyTask_update(void *, int, u8, u8);
int monkeyProcess_update(void *, int);

/* Carries out the event of the mad monkey, mostly an attack, then lets it search or scratch itself; a berserk attack
 * that held the player ends the madness. */
int monkey_MadProcess_act(Action *p, int arg)
{
    Actor *actor = p->actor;
    State next, copy;
    if (!p->task) {
        Obj *n = monkeyProcess_createEvent(actor, p->a18);
        {
            void *old = p->task;
            if (old)
                (*(void (***)(void *))old)[1](old);
        }
        p->task = n;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        monkeyEvent_restart(p->a18, 0);
        if (actor->busy) {
            monkeyBody_endMadness(actor);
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
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
