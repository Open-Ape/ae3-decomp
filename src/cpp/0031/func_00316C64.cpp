#include "common.h"

struct Target;
struct WatchState;

/* What every state of an actor starts with. The vtable pointer of the derived state sits in front of it. */
struct StateBase {
    typedef void (WatchState::*Action)();

    struct ActionSlot {
        Action current;
        ActionSlot(const Action &action) : current(action) {}
    };

    /* const: the store is ordered against the frame restores */
    void *const owner;
    ActionSlot action;

    StateBase(void *actor, const Action &first) : owner(actor), action(first) {}
};

/* Remembers where a target pointer is kept and which target was there when the state started. */
struct WatchState : StateBase {
    float elapsed;
    float limit;
    /* const: as for owner */
    const bool flag;
    Target *const *const source;
    Target *target;

    virtual void run() asm("func_00576B48");

    WatchState(void *actor, Target *const *from, bool on);
};

extern "C" const StateBase::Action D_007082F8; /* first action, func_00576C90 */

/* matching device: gives the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV10WatchState = D_006B1640 - 8");

inline WatchState::WatchState(void *actor, Target *const *from, bool on)
    : StateBase(actor, Action(D_007082F8)), elapsed(0.0f), limit(0.0f), flag(on), source(from), target(*from)
{
}

extern "C" WatchState *func_00316C64(void *owner, Target *const *source, bool flag)
{
    return new WatchState(owner, source, flag);
}
