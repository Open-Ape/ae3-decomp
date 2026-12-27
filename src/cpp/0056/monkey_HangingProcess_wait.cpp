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
    u8 pad10[8];
    Param *param;
    u8 pad1C[0x10];
    Timer timer;
    u8 pad54[4];
    bool active, done;
};

extern const Name D_00707650;
extern "C" {
extern const State monkey_HangingProcess_Step_Hurt, monkey_HangingProcess_Step_NoticeEnemy;
extern u8 gameRandom[];
s32 monkeyProcess_update(Action *, s32);
s32 senses_getAlarm(void *);
s32 MonkeyMotion_isOver(Timer *);
s32 Random_int(void *, s32, s32);
/* The first argument is the return buffer for the 40-byte timer. */
void MonkeyMotion_construct(Timer *, Model *, const Name *, f32);
void monkey_HangingProcess_followHanger(Action *);

/* Plays waiting motions while the monkey hangs, until it is alarmed or hit; after a hit it either recovers in its
 * place or ends the process. */
s32 monkey_HangingProcess_wait(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Slot first, copy, next;
    /* matching device: hold the first state word in t7 across the shared transition. */
    register s32 lo asm("t7");
    s32 hi;
    /* matching device: both transitions prepare the call arguments before the shared state stores. */
    register Action *self asm("a0");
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
change:
            p->state.second = hi;
            p->state.first = lo;
            return monkeyProcess_update(self, arg);
        }
        return 2;
    }
    if (senses_getAlarm(actor->source) == 1) {
        p->timer.model = 0;
        self = p;
        arg = flags;
        /* matching device: keep the call arguments live before entering the shared transition. */
        asm("" : "+r"(self));
        next.state.second = monkey_HangingProcess_Step_NoticeEnemy.second;
        next.state.first = monkey_HangingProcess_Step_NoticeEnemy.first;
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
        if (param && param->count > 0)
            name = param->names[Random_int(gameRandom, 0, param->count)];
        else
            name = D_00707650;
        MonkeyMotion_construct(&t, actor->model, &name, 1.0f);
        *timer = t;
    }
    monkey_HangingProcess_followHanger(p);
    return 0;
}
}
