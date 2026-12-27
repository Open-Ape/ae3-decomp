/*
 * The state machine of the flying saucer zak_ape_ufo: how it changes its state and hands out events. The states are in
 * ufo_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/ufo_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_ape_ufo {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::boot, &Machine::damage, &Machine::destruction, &Machine::dormant, &Machine::idle,
    &Machine::impulse
};

ENEMY_DISPATCH
ENEMY_EVENT(boot)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(dormant)
ENEMY_EVENT(idle)
ENEMY_EVENT(impulse)

} // namespace zak_ape_ufo
} // namespace enemy
