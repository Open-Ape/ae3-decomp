/*
 * The state machine of the flying cameras zak_kiz_cam and zak_kiz_lgt: how it changes its state and hands out events. The states are in
 * kiz_cam_states.h, the code is the same for all enemies (state_machine_code.h).
 */
#include "game/enemies/kiz_cam_states.h"
#include "game/enemies/state_machine_code.h"

namespace enemy {
namespace zak_kiz {

bool Machine::enter(State *next)
{
    return enterState(this, next, process);
}

/* The order is that of enum Event. */
static bool (Machine::*handlers[])(After *) = {
    &Machine::none, &Machine::damage, &Machine::destruction, &Machine::encounter, &Machine::follow,
    &Machine::generation, &Machine::idle
};

ENEMY_DISPATCH
ENEMY_EVENT(damage)
ENEMY_EVENT(destruction)
ENEMY_EVENT(encounter)
ENEMY_EVENT(follow)
ENEMY_EVENT(generation)
ENEMY_EVENT(idle)

} // namespace zak_kiz
} // namespace enemy
