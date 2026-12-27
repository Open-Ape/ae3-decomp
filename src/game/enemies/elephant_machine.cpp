/*
 * The state machine of the elephants zak_zou_...: how it changes its state and hands out events. The states are in
 * elephant_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/elephant_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_zou {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::anger, &Machine::approach, &Machine::boot, &Machine::damage, &Machine::destruction,
    &Machine::dormant, &Machine::idle, &Machine::rush, &Machine::strategy, &Machine::switchStrategy, &Machine::trample
};

ENEMY_DISPATCH
ENEMY_EVENT(anger)
ENEMY_EVENT(approach)
ENEMY_EVENT(boot)
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(dormant)
ENEMY_EVENT(idle)
ENEMY_EVENT(rush)
ENEMY_EVENT(strategy)
ENEMY_EVENT(switchStrategy)
ENEMY_EVENT(trample)

} // namespace zak_zou
} // namespace enemy
