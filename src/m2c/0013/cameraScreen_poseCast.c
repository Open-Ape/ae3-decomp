#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK castKeeper_showActorFrame();
void *FilmList_getCurrentFilm();
void (**filmSave_getInstance(M2C_UNK))();
extern M2C_UNK *D_006A5AA4;
extern M2C_UNK *D_006A5AAC;

/* Puts all actors into the place and motion of the clock's current frame; every step of the camera screen calls it. */
void cameraScreen_poseCast(void) {
s16 *p; s32 v; p = (s16 *)((u8 *)FilmList_getCurrentFilm(D_006A5AAC) + 0x64); v = D_006A59F8->frame;
 { s32 i;
for (i = 0; i < 4; i++) {
 s16 t = *p++;
 if (t != -1) {
 castKeeper_showActorFrame(D_006A5AA4, i, v);
 }
 }
}
}
