/*
 * The state machine of the producers zak_gen_nrm and zak_gen_sky: how it changes its state and hands out events. The states are in
 * gen_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/gen_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_gen {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::damage, &Machine::destruction, &Machine::generation, &Machine::idle
};

ENEMY_DISPATCH
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(generation)
ENEMY_EVENT(idle)

} // namespace zak_gen
} // namespace enemy
