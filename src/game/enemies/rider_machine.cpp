/*
 * The state machine of a monkey that rides on an enemy: how it changes its state and hands out events. The states are in
 * rider_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/rider_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace monkey_rider {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::unused, &Machine::idle
};

ENEMY_DISPATCH
ENEMY_EVENT(unused)
ENEMY_EVENT(idle)

} // namespace monkey_rider
} // namespace enemy
