#include "common.h"

/*
 * Class names are placeholders. The state is a pointer to a member function of the derived class: its constants
 * hold a function address and a zero adjustment, and each change copies them through two stack temporaries.
 */
struct Actor;

struct Task {
    virtual ~Task();
};

template <class Derived>
struct StateMachine : Task {
    typedef s32 (Derived::*State)(s32);

    Actor *actor;
    State state;
    Task *task;
    s32 result;

    StateMachine();
    StateMachine(Actor *owner, State first) : actor(owner), state(first), task(0), result(0) {}

    State change(State next) { return state = next; }
};

/* matching device: give the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV10C_006B1658 = D_006B1660 - 8");

struct C_006B1658 : StateMachine<C_006B1658> {
    void *value;
    bool flag;

    C_006B1658(Actor *owner, void *v, bool f)
        : StateMachine<C_006B1658>(owner, &C_006B1658::run), value(v), flag(f) {}
    ~C_006B1658();
    s32 run(s32) asm("func_00579834");
};

struct Action : StateMachine<Action> {
    bool flag;
    u8 pad19[7];
    void *value;

    ~Action();
    s32 next(s32) asm("func_005782AC");
};

extern "C" {
/* matching device: the last two arguments are passed as words; the definition takes bytes. */
s32 func_003161B8(Task **, s32, s32, s32);
s32 func_00316174(void *, s32);

s32 func_0057819C(Action *self, s32 arg)
{
    if (!self->task) {
        Task *task = new C_006B1658(self->actor, self->value, self->flag);
        delete self->task;
        self->task = task;
    }
    if (func_003161B8(&self->task, arg, 0, 0)) {
        self->change(&Action::next);
        return func_00316174(self, arg);
    }
    return 0;
}
}
