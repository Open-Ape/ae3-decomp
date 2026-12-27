#include "common.h"

extern s32 game_buildKind;
extern u8 playerDebugR1R2;

u8 playerDebug_changesWithR1R2(void) {
    if (game_buildKind == 0) {
        return playerDebugR1R2;
    }
    return 1U;
}
