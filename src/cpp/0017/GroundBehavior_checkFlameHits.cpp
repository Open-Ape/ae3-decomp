#include "common.h"
#include "game/enemies/GroundBehavior.h"

extern "C" void enemy_Flame_interact(void *arg);

/* During interaction, checks for targets in the active flame's reach and sends them hit messages. */
extern "C" void GroundBehavior_checkFlameHits(GroundBehavior *self)
{
    enemy_Flame_interact((u8 *)self->actor + 0x8B0);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
