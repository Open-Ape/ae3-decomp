#include "common.h"
#include "m2c_macros.h"
#include "game/mgs/MGSEndingScene.h"

M2C_UNK spriteLayers_draw();
M2C_UNK mgsTasks_update();
M2C_UNK mgsSaveScreen_open();
M2C_UNK mgsSaveScreen_close();
s32 mgsSaveScreen_isClosed();
M2C_UNK mgsSpecialScreen_open();
M2C_UNK mgsSpecialScreen_close();
s32 mgsSpecialScreen_isClosed();
void *MGSTitleScene_create();

/* Runs once a frame: shows the special screen, then the save screen, and returns the title scene when the player has
 * left both. */
s32 MGSEndingScene_update(MGSEndingScene *self) {
    s32 temp_t6;

    temp_t6 = self->unknown_14;
    if (temp_t6 == 0) {
        mgsSpecialScreen_open();
        goto block_2;
    }
    if (temp_t6 == 1) {
        if (mgsSpecialScreen_isClosed() != 0) {
            mgsSpecialScreen_close();
            mgsSaveScreen_open();
block_2:
            self->unknown_14 = (s32) (self->unknown_14 + 1);
        }
        mgsTasks_update(self->unknown_8);
        spriteLayers_draw();
        return 0;
    }
    if (temp_t6 == 2) {
        if (mgsSaveScreen_isClosed() != 0) {
            mgsSaveScreen_close();
            return MGSTitleScene_create();
        }
        mgsTasks_update(self->unknown_8);
        spriteLayers_draw();
        return 0;
    }
    mgsTasks_update(self->unknown_8);
    spriteLayers_draw();
    return 0;
}
