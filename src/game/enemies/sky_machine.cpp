/*
 * The state machine of the enemy zak_sky_nrm: how it changes its state and hands out events. The states are in
 * sky_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/sky_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_sky_nrm {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::ambush, &Machine::appearance, &Machine::approach, &Machine::damage, &Machine::destruction,
    &Machine::encounter, &Machine::escape, &Machine::ghost, &Machine::idle, &Machine::impulse, &Machine::leave,
    &Machine::provoke
};

ENEMY_DISPATCH
ENEMY_EVENT(ambush)
ENEMY_EVENT(appearance)
ENEMY_EVENT(approach)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(encounter)
ENEMY_EVENT(escape)
ENEMY_EVENT(ghost)
ENEMY_EVENT(idle)
ENEMY_EVENT(impulse)
ENEMY_EVENT(leave)
ENEMY_EVENT(provoke)

} // namespace zak_sky_nrm
} // namespace enemy
