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
    void *unk18, *list;
    u8 pad20[0x18];
    _Bool flag;
} Action;
extern const State D_00705448;
extern const State D_00705450;
extern const State D_00705470;
u8 senses_isSuspicious(int);
void senses_giveUpSearch(int);
int senses_getSearches(int);
void senses_reset(int, int);
void *pathSequence_chooseMotion(Name *, void *);
void *monkeyProcess_createMotion(void *, Name *, f32, f32);
u8 senses_seesDance(int);
int senses_getAlarm(int);
int monkeyTask_update(void **, int, int, int);
int monkeyProcess_update(void *, int);

/* Plays random motions of the escape sequence while the monkey is alarmed; calms it after three searches given up or
 * lets it dance. */
int monkey_DanceWaitProcess_beAlarmed(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->h;
    int a, r;
    if (!p->task) {
        Name name; /* matching device: unused local keeps the dead 32-byte stack slot retail has */
        void *task, *old;
        Name chosen;
        pathSequence_chooseMotion(&chosen, p->list);
        task = monkeyProcess_createMotion(actor, &chosen, 1.0f, 0.0f);
        old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (senses_isSuspicious(h)) {
        senses_giveUpSearch(h);
        if (senses_getSearches(h) >= 3)
            senses_reset(h, 0);
    }
    a = senses_seesDance(h);
    if (monkeyTask_update(&p->task, arg, 0, a || p->flag)) {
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
        } else if (!senses_getAlarm(h)) {
            copy = D_00705470;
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
