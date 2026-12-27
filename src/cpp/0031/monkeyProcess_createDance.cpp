#include "common.h"

extern float game_pictureTime; /* clock */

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

    virtual void run() asm("monkey_DanceProcess_destruct");

    WaitState(void *actor);
};

extern "C" const WaitState::Action D_007067E8; /* &WaitState::idle, monkey_DanceProcess_calmDown */

/* matching device: gives the vtable its address name. The object stores the address of its first function slot. */
asm("_ZTV9WaitState = monkey_DanceProcess_vtable - 8");

inline WaitState::WaitState(void *actor)
    : owner(actor), action(Action(D_007067E8)), start(game_pictureTime), elapsed(0.0f), limit(-1.0f)
{
}

/* Makes the action in which a monkey that sees the genie dance joins in. */
extern "C" WaitState *monkeyProcess_createDance(void *owner)
{
    return new WaitState(owner);
}
