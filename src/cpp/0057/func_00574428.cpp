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
void func_0031495C(Handle *);
void func_00314AE0(Handle *, const Name *);
}

/* matching device: give the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV10C_006B1598 = D_006B15A0 - 8");

struct C_006B1598 : StateMachine<C_006B1598> {
    s32 mode;
    Flag flag;
    s32 x, y;
    Name first, second;
    Handle handle;
    bool sent;

    /* matching device: the constructor is expanded in the function that carries its address name. */
    C_006B1598(Actor *actor, s32 m, Flag f, const NameList *list, s32 px, s32 py) __attribute__((always_inline));
    void update();
    s32 run(s32) asm("func_0057451C");
};

inline C_006B1598::C_006B1598(Actor *actor, s32 m, Flag f, const NameList *list, s32 px, s32 py)
    : StateMachine<C_006B1598>(&C_006B1598::run), mode(m), flag(f)
{
    /* matching device: set the owner after the vtable. */
    new (owner) Owner(actor);
    x = px;
    y = py;
    second.clear();
    func_0031495C(&handle);
    sent = false;
    if (m == 0) {
        if (list->count >= 2)
            second = list->names[1];
    } else {
        func_00314AE0(&handle, &list->names[1]);
    }
    first = list->names[0];
}

extern "C" void func_00574428(C_006B1598 *self, Actor *actor, s32 mode, Flag flag, const NameList *list, s32 x, s32 y)
{
    new (self) C_006B1598(actor, mode, flag, list, x, y);
}
