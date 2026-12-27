#include "common.h"

extern s32 game_buildKind;

/* Tells whether this build of the game keeps the debug tools of the film mode shut. */
s32 CinemaDebug_isLocked(void) {
    return game_buildKind == 2;
}
