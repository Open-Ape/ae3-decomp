#include "common.h"
#include "m2c_macros.h"

M2C_UNK castKeeper_removeActor();
M2C_UNK castKeeper_beforeRemoveActor();
void *FilmList_getCurrentFilm();
void (**filmSave_getInstance(M2C_UNK))();
extern M2C_UNK *D_006A5AA4;
extern M2C_UNK *D_006A5AAC;

/* Frees the monkeys of the film when the sound screen is left. */
void soundScreen_unloadCast(void) {
    s16 *var_s1;
    s32 var_s2;

    var_s1 = (s16 *)((u8 *)FilmList_getCurrentFilm(D_006A5AAC) + 0x64);
    for (var_s2 = 0; var_s2 < 4; var_s2++) {
        s32 v = *var_s1++;
        if (v != -1) {
            castKeeper_beforeRemoveActor(D_006A5AA4, var_s2);
            castKeeper_removeActor(D_006A5AA4, var_s2);
        }
    }
}
