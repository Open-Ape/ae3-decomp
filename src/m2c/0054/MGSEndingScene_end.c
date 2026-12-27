#include "common.h"
#include "m2c_macros.h"
#include "game/mgs/MGSEndingScene.h"

M2C_UNK spriteLayers_delete(M2C_UNK);
M2C_UNK mgsTasks_destroy(s32);

/* Removes the screens and sprite layers of the ending. */
s32 MGSEndingScene_end(MGSEndingScene *self) {
    mgsTasks_destroy(self->unknown_8);
    spriteLayers_delete(0x21);
    spriteLayers_delete(0x1B);
    return 2;
}
