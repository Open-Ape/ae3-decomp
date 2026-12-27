/*
 * The state machine of the robot with a shield, zak_shi_nrm: how it changes its state and hands out events. The states are in
 * shi_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/shi_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_shi {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::damage, &Machine::destruction, &Machine::encounter, &Machine::encounteredSequence,
    &Machine::idle, &Machine::stepSequence
};

ENEMY_DISPATCH
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(encounter)
ENEMY_EVENT(encounteredSequence)
ENEMY_EVENT(idle)
ENEMY_EVENT(stepSequence)

} // namespace zak_shi
} // namespace enemy
