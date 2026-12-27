#include "common.h"
#include "m2c_macros.h"

void bgm_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32);
extern s32 D_006326A8;

/* Stops the music but keeps it loaded; the theater calls it when the title of a film and when the credits appear. */
void FilmList_stopMusic(void) {
    if (SHandle_isAlive(D_006326A8) & 0xFF) {
        bgm_stop(D_006326A8, 0);
    }
}
