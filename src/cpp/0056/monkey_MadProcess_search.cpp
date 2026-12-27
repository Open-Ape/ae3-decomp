#include "common.h"

/* Provisional names. The offsets come from the field accesses below. */
struct Actor {
    u8 pad[0x40];
    s32 mode;
    u8 pad44[8];
    f32 value;

    bool isMode(s32 other) const { return mode == other; }
};

struct Task {
    virtual ~Task();
};

/* The state is a pointer to a member function of the derived class. */
template <class Derived>
struct StateMachine : Task {
    typedef s32 (Derived::*State)(s32);

    Actor *actor;
    State state;
    Task *task;
    s32 result;

    State change(State next) { return state = next; }
};

struct Action : StateMachine<Action> {
    s32 flag;

    ~Action();
    s32 onZero(s32) asm("monkey_MadProcess_scratch");
    s32 onFlag(s32) asm("monkey_MadProcess_act");
    s32 onDefault(s32) asm("monkey_MadProcess_showAnger");
};

extern "C" {
s32 monkeyBody_canThrowGadget(Actor *);
void monkeyBody_throwGadget(Actor *);
Task *monkeyProcess_createSearch(Actor *);
s32 player_isAlive(void);
s32 monkeyBody_getEvent(Actor *);
/* matching device: the last two arguments are passed as words; the definition takes bytes. */
s32 monkeyTask_update(Task **, s32, s32, s32);
void monkeyBody_endMadness(Actor *);
s32 monkeyProcess_update(void *, s32);

/* Lets the mad monkey search the player until an event such as an attack is due or the madness has passed; the process
 * ends in water or if the player is dead. */
s32 monkey_MadProcess_search(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Task **slot = &self->task;

    if (!*slot) {
        if (monkeyBody_canThrowGadget(actor))
            monkeyBody_throwGadget(actor);
        Task *task = monkeyProcess_createSearch(actor);
        delete self->task;
        self->task = task;
    }

    bool stop = actor->isMode(1) || !player_isAlive();
    bool zero = actor->value == 0.0f;
    if (!stop && !zero)
        self->flag = monkeyBody_getEvent(actor);
    else
        self->flag = 0;

    if (monkeyTask_update(slot, arg, stop || zero || self->flag, 0)) {
        if (stop) {
            monkeyBody_endMadness(actor);
            return 2;
        }
        if (zero)
            self->change(&Action::onZero);
        else if (self->flag)
            self->change(&Action::onFlag);
        else
            self->change(&Action::onDefault);
        return monkeyProcess_update(self, arg);
    }
    return 0;
}
}
