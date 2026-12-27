#include "common.h"
#include "m2c_macros.h"
#include "game/mgs/MGSEndingScene.h"

void stageFiles_loadDirectory();
void screenFade_toBlack(f32);
_Bool spriteLayers_create();
void *mgsTasks_create();
void * mgsSaveScreen_create();
void * mgsSpecialScreen_create();
void MemoryManager_pushGroup();
extern struct { u8 pad[0x28]; s32 count; } D_00693A28;
extern M2C_UNK D_006F9510;
extern M2C_UNK D_006F9520;

/* Loads the ending, makes its two screens and counts one more finished game, up to 99. */
void MGSEndingScene_begin(MGSEndingScene *self) {
    s32 temp_t7;
    void *temp_v0;

    MemoryManager_pushGroup(&D_006F9510);
    stageFiles_loadDirectory(&D_006F9520);
    spriteLayers_create(0x21, 8, 0x40);
    spriteLayers_create(0x1B, 0x10, 0x30);
    temp_v0 = mgsTasks_create();
    *(void **)&self->unknown_8 = temp_v0;
    self->unknown_C = mgsSpecialScreen_create(temp_v0, 1);
    self->unknown_10 = mgsSaveScreen_create((void *)self->unknown_8, 2);
    screenFade_toBlack(0.0f);
    self->unknown_14 = 0;
    temp_t7 = D_00693A28.count + 1;
    D_00693A28.count = temp_t7;
    if (temp_t7 >= 0x64) {
        D_00693A28.count = 0x63;
    }
}
