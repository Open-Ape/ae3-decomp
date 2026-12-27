#include "common.h"
#include "game/enemies/enemy_Thief.h"

/* Puts the sequence cursor back to the start of the text in the profile, at the start and at the end of each encounter. */
s32 enemy_Thief_onEncounteredSequence(enemy_Thief *self) {
    *(s32 *)&self->unknown_734 = (s32) ((s32)self->param + 0x1A0);
    return 0;
}
