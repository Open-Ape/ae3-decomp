#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {
u128 *getPlayer();

/* Position of the player in the stage; the origin if there is no player. */
u128 getPlayerPosition(void)
{
    u128 *p = getPlayer();
    return p ? p[3] : (u128)vz;
}
}
