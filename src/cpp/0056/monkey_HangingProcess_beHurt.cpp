#include "common.h"

/* Layout inferred from the two state words and the 40-byte mover copy. */
struct State { int first, second; };
/* matching device: keep a separate 16-byte stack slot for each state copy. */
struct Slot { State state; } __attribute__((aligned(16)));
struct Name {
    s128 v[2];
    /* matching device: the timer constructor gets a two-quadword copy of the name. */
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Mover { int w[10]; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; u8 pad18[8]; int h; };
struct Data { u8 pad[0x60]; Name name; };
struct Param { u8 pad[0x40]; Data *data; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[0xC];
    Param *param;
    u8 pad20[0xC];
    Mover mover;
    u8 pad54[5];
    bool flag;
};
extern "C" const State monkey_HangingProcess_Step_Alarmed, monkey_HangingProcess_Step_Wait;
extern "C" Mover MonkeyMotion_construct(Body *, Name, f32);
extern "C" int MonkeyMotion_isOver(Mover *);
extern "C" void monkey_playHurtSounds(u128);
extern "C" int monkeyProcess_update(void *, int);
extern "C" void monkeyBody_setMood(Actor *, int);
extern "C" int senses_getAlarm(int);
extern "C" void monkey_HangingProcess_followHanger(Action *);

/* Plays the hurt motion and cry of a hanging monkey that keeps its hold, then goes on alarmed or waiting; used only
 * for the sticker monkey. */
extern "C" int monkey_HangingProcess_beHurt(Action *p, int arg)
{
    Mover *m = &p->mover;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!m->w[0]) {
        monkeyBody_setMood(actor, 2);
        Mover r = MonkeyMotion_construct(body, p->param->data->name, 1.0f);
        *m = r;
        monkey_playHurtSounds(body->pos);
    } else if (MonkeyMotion_isOver(m)) {
        Slot first, copy, next;
        int h = actor->h;
        p->flag = false;
        if (senses_getAlarm(h) == 1) {
            /* matching device: keep each mover reset in its own branch. */
            asm("sw $0,%0" : "=m"(m->w[0]));
            first.state = monkey_HangingProcess_Step_Alarmed;
            __builtin_memcpy(&copy.state, &first.state, sizeof(State));
            p->state.first = copy.state.first;
            next.state.first = copy.state.first;
            p->state.second = copy.state.second;
            next.state.second = copy.state.second;
        } else {
            /* matching device: reset before preparing the two arguments for the actor call. */
            asm("sw $0,%0" : "=m"(m->w[0]) : : "a0", "a1");
            next.state = monkey_HangingProcess_Step_Wait;
            __builtin_memcpy(&copy.state, &next.state, sizeof(State));
            p->state.first = copy.state.first;
            first.state.first = copy.state.first;
            p->state.second = copy.state.second;
            first.state.second = copy.state.second;
            monkeyBody_setMood(actor, 0);
        }
        return monkeyProcess_update(p, arg);
    }
    monkey_HangingProcess_followHanger(p);
    return 0;
}
