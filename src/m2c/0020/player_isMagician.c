#include "common.h"

extern s32 D_0064991C;

/* Whether the player wears the costume of the magician; the music manager then prepares for the song of the genie's
 * dance. */
s32 player_isMagician(void) {
    return D_0064991C == 4;
}
