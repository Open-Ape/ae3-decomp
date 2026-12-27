#include "common.h"
#include "m2c_macros.h"
#include "game/mgs/MGSGameoverScene.h"

M2C_UNK mgsTasks_destroy(s32);

/* Removes the game over screen. */
s32 MGSGameoverScene_end(MGSGameoverScene *self) {
    mgsTasks_destroy((s32)self->task);
    return 2;
}
