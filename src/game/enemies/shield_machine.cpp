/*
 * The state machine of the electric shield: how it changes its state and hands out events. The states are in
 * shield_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/shield_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace shield {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::damage, &Machine::destruction, &Machine::idle
};

ENEMY_DISPATCH
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(idle)

} // namespace shield
} // namespace enemy
