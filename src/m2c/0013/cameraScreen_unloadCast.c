#include "common.h"
#include "m2c_macros.h"

M2C_UNK castKeeper_removeActor();
M2C_UNK castKeeper_beforeRemoveActor();
void *FilmList_getCurrentFilm();
void (**filmSave_getInstance(M2C_UNK))();
extern M2C_UNK *D_006A5AA4;
extern M2C_UNK *D_006A5AAC;

/* Removes the actors of the film when the camera screen closes. */
void cameraScreen_unloadCast(void) {
    s16 *p;
    s32 i;

    p = (s16 *)((u8 *)FilmList_getCurrentFilm(D_006A5AAC) + 0x64);
    for (i = 0; i < 4; i++) {
        s16 t = *p++;
        if (t != -1) {
            castKeeper_beforeRemoveActor(D_006A5AA4, i);
            castKeeper_removeActor(D_006A5AA4, i);
        }
    }
}
