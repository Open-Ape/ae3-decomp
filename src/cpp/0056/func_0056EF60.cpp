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
    s32 onZero(s32) asm("func_0056F390");
    s32 onFlag(s32) asm("func_0056F120");
    s32 onDefault(s32) asm("func_0056F244");
};

extern "C" {
s32 func_00310358(Actor *);
void func_003102D4(Actor *);
Task *func_00316328(Actor *);
s32 func_0031765C(void);
s32 func_0030FF80(Actor *);
/* matching device: the last two arguments are passed as words; the definition takes bytes. */
s32 func_003161B8(Task **, s32, s32, s32);
void func_00310650(Actor *);
s32 func_00316174(void *, s32);

s32 func_0056EF60(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Task **slot = &self->task;

    if (!*slot) {
        if (func_00310358(actor))
            func_003102D4(actor);
        Task *task = func_00316328(actor);
        delete self->task;
        self->task = task;
    }

    bool stop = actor->isMode(1) || !func_0031765C();
    bool zero = actor->value == 0.0f;
    if (!stop && !zero)
        self->flag = func_0030FF80(actor);
    else
        self->flag = 0;

    if (func_003161B8(slot, arg, stop || zero || self->flag, 0)) {
        if (stop) {
            func_00310650(actor);
            return 2;
        }
        if (zero)
            self->change(&Action::onZero);
        else if (self->flag)
            self->change(&Action::onFlag);
        else
            self->change(&Action::onDefault);
        return func_00316174(self, arg);
    }
    return 0;
}
}
