/*
 * The state machine of the gun on the back of an elephant: how it changes its state and hands out events. The states are in
 * gunpod_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/gunpod_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace gunpod {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::attack, &Machine::destruction, &Machine::dormant, &Machine::idle
};

ENEMY_DISPATCH
ENEMY_EVENT(attack)
ENEMY_EVENT(destruction)
ENEMY_EVENT(dormant)
ENEMY_EVENT(idle)

} // namespace gunpod
} // namespace enemy
