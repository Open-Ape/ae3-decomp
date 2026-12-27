#include "common.h"
#include "m2c_macros.h"

M2C_UNK SoundStream_close(s32);
extern void *D_00693D20;

/* Stops the music of the title menu before a radio call or the save screen opens. */
void mgsTitleMenu_stopMusic(void) {
    s32 temp_t7;
    void *temp_s0;

    temp_s0 = D_00693D20;
    if (temp_s0 != NULL) {
        temp_t7 = M2C_FIELD(temp_s0, s32 *, 0x1DC);
        if (temp_t7 != -1) {
            SoundStream_close(temp_t7);
            M2C_FIELD(temp_s0, s32 *, 0x1DC) = -1;
        }
    }
}
