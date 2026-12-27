/*
 * The state machine of the monkey robot zak_srb_nrm: how it changes its state and hands out events. The states are in
 * srb_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/srb_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_srb_nrm {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::anger, &Machine::boot, &Machine::damage, &Machine::destruction, &Machine::dormant,
    &Machine::idle, &Machine::impulse
};

ENEMY_DISPATCH
ENEMY_EVENT(anger)
ENEMY_EVENT(boot)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(dormant)
ENEMY_EVENT(idle)
ENEMY_EVENT(impulse)

} // namespace zak_srb_nrm
} // namespace enemy
