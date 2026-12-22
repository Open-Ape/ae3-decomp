#include "common.h"

extern float D_00635488; /* clock */

/* Waiting state of an actor: starts in `idle` and keeps the time it was made. */
struct WaitState {
    typedef void (WaitState::*Action)();

    struct ActionSlot {
        Action current;
        ActionSlot(const Action &action) : current(action) {}
    };

    void *const owner;
    ActionSlot action;
    /* const: this store is ordered against the frame restores */
    const float start;
    float elapsed;
    int unused18[2];
    float limit;

    virtual void run() asm("func_00565810");

    WaitState(void *actor);
};

extern "C" const WaitState::Action D_007067E8; /* &WaitState::idle, func_00565858 */

/* matching device: gives the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV9WaitState = D_006B1060 - 8");

inline WaitState::WaitState(void *actor)
    : owner(actor), action(Action(D_007067E8)), start(D_00635488), elapsed(0.0f), limit(-1.0f)
{
}

extern "C" WaitState *func_00310D94(void *owner)
{
    return new WaitState(owner);
}
