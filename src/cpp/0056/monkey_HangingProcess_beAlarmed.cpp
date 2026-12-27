#include "common.h"

/* Inferred from the state transitions, 40-byte timer and indexed name copies. */
struct Model;
/* Only the model is read here. The remaining 36 bytes are copied as a unit. */
struct Timer {
    Model *model;
    union {
        struct { f32 markers[6]; s32 count; f32 speed, inverse; } active;
        u8 bytes[0x24];
    };
};
struct State { s32 first, second; };
/* matching device: each state temporary occupies a separate 16-byte slot. */
struct Slot { State state; } __attribute__((aligned(16)));
struct Name {
    s128 v[2];
    Name &operator=(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
        return *this;
    }
};
struct Actor { u8 pad[0x14]; Model *model; u8 pad18[8]; void *source; };
struct Param { u8 pad[0x40]; const Name *names; s32 count; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[0xC];
    Param *param;
    u8 pad20[0xC];
    Timer timer;
    u8 pad54[4];
    bool active, done;
};

extern const Name D_00707700;
extern "C" {
extern const State monkey_HangingProcess_Step_Hurt, monkey_HangingProcess_Step_Wait, monkey_HangingProcess_Step_Shoot;
extern u8 gameRandom[];
s32 monkeyProcess_update(Action *, s32);
u8 senses_isSuspicious(void *);
void senses_giveUpSearch(void *);
s32 senses_getSearches(void *);
void senses_reset(void *, s32);
s32 senses_getAlarm(void *);
void monkeyBody_setMood(Actor *, s32);
void *monkeyBody_getEvent(Actor *);
s32 MonkeyMotion_isOver(Timer *);
s32 Random_int(void *, s32, s32);
/* The first argument is the return buffer for the 40-byte timer. */
void MonkeyMotion_construct(Timer *, Model *, const Name *, f32);
void monkey_HangingProcess_followHanger(Action *);

/* Lets the alarmed monkey struggle where it hangs, shoot when an event is due, and calm down after three searches
 * given up. */
s32 monkey_HangingProcess_beAlarmed(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    void *source = actor->source;
    Slot first, copy, next;
    /* matching device: hold the first state word in t7 across the shared transition. */
    register s32 lo asm("t7");
    s32 hi;
    /* matching device: both transitions prepare the arguments before the shared state stores. */
    register Action *self asm("a0");
    /* matching device: carry the flags in a1 on both incoming paths. */
    register s32 arg asm("a1");

    if (p->done) {
        if (p->active) {
            p->timer.model = 0;
            self = p;
            arg = flags;
            first.state = monkey_HangingProcess_Step_Hurt;
            __builtin_memcpy(&copy.state, &first.state, sizeof(State));
            lo = copy.state.first;
            hi = copy.state.second;
            next.state.first = lo;
            next.state.second = hi;
            /* matching device: complete the stack copy before assigning the state. */
            while (0) {}
change:
            p->state.second = hi;
            p->state.first = lo;
            return monkeyProcess_update(self, arg);
        }
        return 2;
    }
    if (senses_isSuspicious(source)) {
        senses_giveUpSearch(source);
        if (senses_getSearches(source) >= 3)
            senses_reset(source, 0);
    }
    if (!senses_getAlarm(source)) {
        p->timer.model = 0;
        next.state = monkey_HangingProcess_Step_Wait;
        __builtin_memcpy(&copy.state, &next.state, sizeof(State));
        p->state.first = copy.state.first;
        first.state.first = copy.state.first;
        p->state.second = copy.state.second;
        first.state.second = copy.state.second;
        monkeyBody_setMood(actor, 0);
        return monkeyProcess_update(p, flags);
    }
    if (monkeyBody_getEvent(actor)) {
        p->timer.model = 0;
        self = p;
        arg = flags;
        /* matching device: keep the call arguments live before entering the shared transition. */
        asm("" : "+r"(self));
        next.state.second = monkey_HangingProcess_Step_Shoot.second;
        next.state.first = monkey_HangingProcess_Step_Shoot.first;
        __builtin_memcpy(&copy.state, &next.state, sizeof(State));
        lo = copy.state.first;
        hi = copy.state.second;
        first.state.first = lo;
        first.state.second = hi;
        goto change;
    }

    Timer *timer = &p->timer;
    if (!timer->model || MonkeyMotion_isOver(timer)) {
        Param *param = p->param;
        Timer t;
        Name name;
        if (param && param->count >= 3)
            name = param->names[Random_int(gameRandom, 1, 3)];
        else
            name = D_00707700;
        MonkeyMotion_construct(&t, actor->model, &name, 1.0f);
        *timer = t;
    }
    monkey_HangingProcess_followHanger(p);
    return 0;
}
}
