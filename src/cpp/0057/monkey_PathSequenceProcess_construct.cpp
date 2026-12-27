#include "common.h"

/* Constructor of a name-selecting action. Class and field names are guesses from the stores and calls below. */
typedef int Quad __attribute__((vector_size(16)));

struct Actor;

struct Task {
    virtual void update();
};

/* matching device: the owner never changes, so its store keeps its place after the register saves. */
struct Owner {
    Actor *const actor;
    Owner(Actor *a) : actor(a) {}
};

/* The state is a pointer to a member function of the derived class. */
template <class Derived>
struct StateMachine : Task {
    typedef s32 (Derived::*State)(s32);

    u32 owner[1];
    State state;
    s32 task; /* the empty task slot, cleared as a word */
    s32 result;

    StateMachine(State first) : state(first), task(0), result(0) {}
};

/* A 32-byte name. */
struct Name {
    Quad half[2];

    void clear()
    {
        half[0] = (Quad)(u128)0;
        half[1] = (Quad)(u128)0;
    }
};

struct NameList {
    u8 pad[0x48];
    Name *names;
    s32 count;
};

struct Handle {
    s32 id;
};

/* One byte that arrives in a register and is copied without a test. */
struct Flag {
    bool on;
};

inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

extern "C" {
void TriggerWatch_construct(Handle *);
void TriggerWatch_setName(Handle *, const Name *);
}

/* matching device: give the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV26monkey_PathSequenceProcess = monkey_PathSequenceProcess_vtable - 8");

struct monkey_PathSequenceProcess : StateMachine<monkey_PathSequenceProcess> {
    s32 mode;
    Flag flag;
    s32 x, y;
    Name first, second;
    Handle handle;
    bool sent;

    /* matching device: the constructor is expanded in the function that carries its address name. */
    monkey_PathSequenceProcess(Actor *actor, s32 m, Flag f, const NameList *list, s32 px, s32 py) __attribute__((always_inline));
    void update();
    s32 run(s32) asm("monkey_PathSequenceProcess_wait");
};

inline monkey_PathSequenceProcess::monkey_PathSequenceProcess(Actor *actor, s32 m, Flag f, const NameList *list, s32 px, s32 py)
    : StateMachine<monkey_PathSequenceProcess>(&monkey_PathSequenceProcess::run), mode(m), flag(f)
{
    /* matching device: set the owner after the vtable. */
    new (owner) Owner(actor);
    x = px;
    y = py;
    second.clear();
    TriggerWatch_construct(&handle);
    sent = false;
    if (m == 0) {
        if (list->count >= 2)
            second = list->names[1];
    } else {
        TriggerWatch_setName(&handle, &list->names[1]);
    }
    first = list->names[0];
}

extern "C" void monkey_PathSequenceProcess_construct(monkey_PathSequenceProcess *self, Actor *actor, s32 mode, Flag flag, const NameList *list, s32 x, s32 y)
{
    new (self) monkey_PathSequenceProcess(actor, mode, flag, list, x, y);
}
