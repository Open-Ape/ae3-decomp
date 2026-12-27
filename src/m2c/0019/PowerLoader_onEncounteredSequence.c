#include "common.h"
#include "game/enemies/PowerLoader.h"

/* Rewinds the loader's encounter sequence to the first symbol in its settings. */
s32 PowerLoader_onEncounteredSequence(PowerLoader *self) {
    *(s32 *)&self->unknown_6DC = (s32) ((s32)self->param + 0x1A0);
    return 0;
}
