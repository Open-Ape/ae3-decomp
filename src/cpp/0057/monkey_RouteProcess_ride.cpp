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
asm("_ZTV23monkey_RouteRideProcess = monkey_RouteRideProcess_vtable - 8");

struct monkey_RouteRideProcess : StateMachine<monkey_RouteRideProcess> {
    void *value;
    bool flag;

    monkey_RouteRideProcess(Actor *owner, void *v, bool f)
        : StateMachine<monkey_RouteRideProcess>(owner, &monkey_RouteRideProcess::run), value(v), flag(f) {}
    ~monkey_RouteRideProcess();
    s32 run(s32) asm("monkey_RouteRideProcess_goToVehicle");
};

struct Action : StateMachine<Action> {
    bool flag;
    u8 pad19[7];
    void *value;

    ~Action();
    s32 next(s32) asm("monkey_RouteProcess_chooseNextPoint");
};

extern "C" {
/* matching device: the last two arguments are passed as words; the definition takes bytes. */
s32 monkeyTask_update(Task **, s32, s32, s32);
s32 monkeyProcess_update(void *, s32);

/* Step of a route for the action !ride: the monkey runs to a vehicle and boards it; if that fails it goes on to the
 * next point. */
s32 monkey_RouteProcess_ride(Action *self, s32 arg)
{
    if (!self->task) {
        Task *task = new monkey_RouteRideProcess(self->actor, self->value, self->flag);
        delete self->task;
        self->task = task;
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        self->change(&Action::next);
        return monkeyProcess_update(self, arg);
    }
    return 0;
}
}
