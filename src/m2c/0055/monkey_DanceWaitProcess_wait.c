#include "common.h"

typedef struct { int first, second; } State;
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0x20]; int h; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    State state;
    void *task;
    u8 pad14[4];
    void *list;
    u8 pad1C[0x1C];
    _Bool flag;
} Action;
extern const State D_00705448;
extern const State D_00705450;
extern const State D_00705458;
void monkeyBody_setMood(Actor *, int);
Name pathSequence_chooseMotion(void *);
void *monkeyProcess_createMotion(void *, Name, f32, f32);
int senses_seesDance(int);
int senses_getAlarm(int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Plays random waiting motions until the monkey sees a dance, is hit or is alarmed, and then changes to the matching
 * step. */
int monkey_DanceWaitProcess_wait(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int a, b, r;
    if (!p->task) {
        Name name; /* matching device: unused local keeps the dead 32-byte stack slot retail has */
        void *task, *old;
        monkeyBody_setMood(actor, 0);
        task = monkeyProcess_createMotion(actor, pathSequence_chooseMotion(p->list), 1.0f, 0.0f);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    a = senses_seesDance(h);
    b = senses_getAlarm(h) == 1;
    if (monkeyTask_update(&p->task, arg, 0, a || b || p->flag)) {
        State next, copy;
        if (a) {
            next = D_00705448;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (p->flag) {
            copy = D_00705450;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else if (b) {
            copy = D_00705458;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        r = monkeyProcess_update(p, arg);
    } else {
        r = 0;
    }
    return r;
}
