#include "common.h"
#include "m2c_macros.h"

void bgm_play(s32);
s32 SHandle_isAlive(s32);
extern s32 D_006326A8;

/* Starts the music that was loaded last, unless the number stands for silence. */
void FilmList_playMusic(void *arg0) {
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x14);
    if ((temp_t6 != 0) && (temp_t6 != 0x15) && (SHandle_isAlive(D_006326A8) & 0xFF)) {
        bgm_play(D_006326A8);
    }
}
