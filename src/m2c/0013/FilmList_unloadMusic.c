#include "common.h"
#include "m2c_macros.h"

M2C_UNK bgm_unload(s32);
void bgm_stop(s32, M2C_UNK);
void bgm_kill(s32);
s32 SHandle_isAlive(s32);
extern s32 D_006326A8;

/* Stops the current film or menu music and frees it. */
void FilmList_unloadMusic(void) {
    if (SHandle_isAlive(D_006326A8) & 0xFF) {
        bgm_stop(D_006326A8, 0);
        bgm_unload(D_006326A8);
        bgm_kill(D_006326A8);
    }
}
