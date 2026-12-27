/*
 * The state machine of the pigs zak_btk_...: how it changes its state and hands out events. The states are in
 * btk_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/btk_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_btk {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::appearance, &Machine::approach, &Machine::damage, &Machine::destruction,
    &Machine::encounter, &Machine::encounteredSequence, &Machine::escape, &Machine::ghost, &Machine::idle,
    &Machine::impulse, &Machine::stepSequence
};

ENEMY_DISPATCH
ENEMY_EVENT(appearance)
ENEMY_EVENT(approach)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(encounter)
ENEMY_EVENT(encounteredSequence)
ENEMY_EVENT(escape)
ENEMY_EVENT(ghost)
ENEMY_EVENT(idle)
ENEMY_EVENT(impulse)
ENEMY_EVENT(stepSequence)

} // namespace zak_btk
} // namespace enemy
