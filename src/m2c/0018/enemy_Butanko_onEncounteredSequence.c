#include "common.h"
#include "game/enemies/enemy_Butanko.h"

/* Resets the sequence cursor to the start of the profile string. */
s32 enemy_Butanko_onEncounteredSequence(enemy_Butanko *self) {
    *(s32 *)&self->unknown_7A4 = (s32) ((s32)self->param + 0x1A0);
    return 0;
}
