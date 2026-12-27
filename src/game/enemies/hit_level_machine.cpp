/*
 * The state machine of the hits on an enemy that a monkey rides: how it changes its state and hands out events. The states are in
 * hit_level_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/hit_level_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace hit_level {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::heavyHit, &Machine::recover, &Machine::mediumHit, &Machine::lightHit
};

ENEMY_DISPATCH
ENEMY_EVENT(heavyHit)
ENEMY_EVENT(recover)
ENEMY_EVENT(mediumHit)
ENEMY_EVENT(lightHit)

} // namespace hit_level
} // namespace enemy
