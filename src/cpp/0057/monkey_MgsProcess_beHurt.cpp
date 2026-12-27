#include "common.h"

struct State { int first, second; };
struct Obj { virtual ~Obj(); };
struct Actor { u8 pad[0x20]; int handle; u8 pad24[0x20]; f32 amount; };
struct Action {
    void *vt;
    Actor *actor;
    u8 pad08[0x28];
    State state;
    Obj *task;
    int pad3C;
    bool restart;
    int id;
    u8 pad48[8];
    u128 pos;
    u8 pad60[0x10];
    f32 distance;
};

extern "C" {
extern const State D_00707CD0, D_00707D30, D_00707D20;
void senses_switchOff(int);
void monkeyBody_setMood(Actor *, int);
int isPlayer(int);
void monkey_MgsProcess_dropDogTag(Action *);
void senses_reset(int, int);
Obj *monkeyProcess_createDizzy(Actor *, f32);
Obj *monkeyProcess_createKnockDown(Actor *, u128);
Obj *monkeyProcess_createFlinch(Actor *, u128);
int monkeyTask_update(Obj **, int, int, int);
void senses_switchOn(int);
int mgsStage_getAlertState();
int senses_getAlarm(int);
void monkeyBody_noticeHit(Actor *, u128 *);
int monkeyProcess_update(Action *, int);

/* Lets a guard that was hit flinch, fall or, without stamina, stand dizzy for a time by the power; a strong hit of the
 * player also wins its dog tag. */
int monkey_MgsProcess_beHurt(Action *p, int arg)
{
    Actor *actor = p->actor;
    int h = actor->handle;
    if (!p->task || p->restart) {
        senses_switchOff(h);
        monkeyBody_setMood(actor, 2);
        if (isPlayer(p->id) && p->distance >= 30.0f)
            monkey_MgsProcess_dropDogTag(p);
        Obj *n;
        if (actor->amount <= 0.0f) {
            senses_reset(h, 0);
            n = monkeyProcess_createDizzy(actor, (p->distance - 20.0f) * 0.19999999f + 4.0f);
        } else if (p->distance >= 20.0f) {
            n = monkeyProcess_createKnockDown(actor, p->pos);
        } else {
            n = monkeyProcess_createFlinch(actor, p->pos);
        }
        delete p->task;
        p->task = n;
    }
    if (monkeyTask_update(&p->task, arg, 0, 0)) {
        senses_switchOn(h);
        State next, copy;
        if (mgsStage_getAlertState() == 2 || mgsStage_getAlertState() == 3) {
            next = D_00707CD0;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
        } else if (senses_getAlarm(h) == 1) {
            copy = D_00707D30;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        } else {
            monkeyBody_noticeHit(actor, &p->pos);
            copy = D_00707D20;
            p->state.first = copy.first;
            next.first = copy.first;
            p->state.second = copy.second;
            next.second = copy.second;
        }
        return monkeyProcess_update(p, arg);
    }
    return 0;
}
}
