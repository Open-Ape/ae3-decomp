#include "common.h"

extern s32 D_0064991C;

/* Whether the player is transformed by a costume; the music manager asks it when an area is left or entered. */
s32 player_wearsCostume(void) {
    return D_0064991C != 0;
}
