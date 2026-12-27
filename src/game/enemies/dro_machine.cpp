/*
 * The state machine of the thieves zak_dro_...: how it changes its state and hands out events. The states are in
 * dro_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/dro_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_dro {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::appearance, &Machine::approach, &Machine::collection, &Machine::damage,
    &Machine::destruction, &Machine::encounter, &Machine::encounteredSequence, &Machine::flight, &Machine::ghost,
    &Machine::idle, &Machine::stepSequence, &Machine::teleport
};

ENEMY_DISPATCH
ENEMY_EVENT(appearance)
ENEMY_EVENT(approach)
ENEMY_EVENT(collection)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(encounter)
ENEMY_EVENT(encounteredSequence)
ENEMY_EVENT(flight)
ENEMY_EVENT(ghost)
ENEMY_EVENT(idle)
ENEMY_EVENT(stepSequence)
ENEMY_EVENT(teleport)

} // namespace zak_dro
} // namespace enemy
