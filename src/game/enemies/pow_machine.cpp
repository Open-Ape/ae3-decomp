/*
 * The state machine of the power loader zak_pow_nrm: how it changes its state and hands out events. The states are in
 * pow_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/pow_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_pow {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::appearance, &Machine::damage, &Machine::destruction, &Machine::dormant,
    &Machine::encounter, &Machine::encounteredSequence, &Machine::idle, &Machine::impulse, &Machine::look,
    &Machine::stepSequence, &Machine::transformation
};

ENEMY_DISPATCH
ENEMY_EVENT(appearance)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(dormant)
ENEMY_EVENT(encounter)
ENEMY_EVENT(encounteredSequence)
ENEMY_EVENT(idle)
ENEMY_EVENT(impulse)
ENEMY_EVENT(look)
ENEMY_EVENT(stepSequence)
ENEMY_EVENT(transformation)

} // namespace zak_pow
} // namespace enemy
