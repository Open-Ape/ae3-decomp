/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter.h"
#include "game/bosses/specter_local.h"

extern "C" {
extern const char specterName[] asm("D_006C0100"); /* "Specter" */
Entity *entities_find(const Octaword &name);
u128 boss_blendDirection(u128 from, u128 to, f32 rate); /* turns a direction toward another; rate per second */
void boss_StartDemoSP2_turnFriend(boss_StartDemoSP2 *self);
}

/* v without its height, with the length 1. */
static inline u128 levelDirection(Vec v)
{
    return bits(normalize((Vec)withHeight((u128)v, 0.0f)));
}

/* The friend turns slowly to the middle between Specter and the player. boss_StartDemoSP2_stateFree
 * calls this in every frame. */
void boss_StartDemoSP2_turnFriend(boss_StartDemoSP2 *self)
{
    /* matching device: both names in one place on the stack, the later one first. */
    struct {
        Octaword second, first;
    } names;

    if (entities_find(writeName(&names.first, specterName))) {
        u128 sum = boss_getPlayerPosition();
        sum = add(sum, (u128 &)entities_find(writeName(&names.second, specterName))->position);
        self->friendDirection = boss_blendDirection(
            self->friendDirection, levelDirection(subtract(times((Vec)sum, 0.5f), (Vec)self->friendPlace.value)), 0.8f);
    }
}
