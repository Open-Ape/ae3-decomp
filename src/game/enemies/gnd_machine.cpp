/*
 * The state machine of the enemies on foot (zak_gnd_...): how it changes its state and hands out events. The states are in
 * gnd_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/gnd_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_gnd {

s32 Process::interactAppearance(Machine *machine)
{
    return 0;
}

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::appearance, &Machine::approach, &Machine::attack, &Machine::damage, &Machine::dance,
    &Machine::die, &Machine::encounter, &Machine::encounteredSequence, &Machine::finishDance, &Machine::hover,
    &Machine::idle, &Machine::impulse, &Machine::look, &Machine::provoke, &Machine::puppet, &Machine::reset,
    &Machine::stepSequence, &Machine::stop
};

ENEMY_DISPATCH
ENEMY_EVENT(appearance)
ENEMY_EVENT(approach)
ENEMY_EVENT(attack)
ENEMY_EVENT(damage)
ENEMY_EVENT(dance)
ENEMY_EVENT(die)
ENEMY_EVENT(encounter)
ENEMY_EVENT(encounteredSequence)
ENEMY_EVENT(finishDance)
ENEMY_EVENT(hover)
ENEMY_EVENT(idle)
ENEMY_EVENT(impulse)
ENEMY_EVENT(look)
ENEMY_EVENT(provoke)
ENEMY_EVENT(puppet)
ENEMY_EVENT(reset)
ENEMY_EVENT(stepSequence)
ENEMY_EVENT(stop)

} // namespace zak_gnd
} // namespace enemy
