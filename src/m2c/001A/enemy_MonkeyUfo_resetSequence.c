#include "common.h"
#include "game/enemies/enemy_MonkeyUfo.h"

/* Points the sequence cursor at the first symbol of the text in the enemy settings. */
s32 enemy_MonkeyUfo_resetSequence(enemy_MonkeyUfo *self) {
    self->unknown_6E4 = (s32) (self->unknown_20 + 0x1A0);
    return 0;
}
