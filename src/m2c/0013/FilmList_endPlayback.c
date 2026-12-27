#include "common.h"
#include "m2c_macros.h"

M2C_UNK captionKeeper_hide();
M2C_UNK castKeeper_beforeRemoveActor();
extern M2C_UNK (**D_0062E984)();
extern void ****D_006A5AA4;
extern s32 D_006A5AB0;

/* Removes the actors of the current film and the caption on the screen after a film was played. */
void FilmList_endPlayback(void *arg0) {
    s32 var_s1;

    var_s1 = 0;
    do {
        if (M2C_FIELD(((var_s1 * 2) + ((M2C_FIELD(arg0, s32 *, 8) << 8) + M2C_FIELD(arg0, s32 *, 0xC))), s16 *, 0x64) != -1) {
            castKeeper_beforeRemoveActor(D_006A5AA4, var_s1);
            castKeeper_removeActor(D_006A5AA4, var_s1);
        }
        var_s1 += 1;
    } while (var_s1 < 4);
    captionKeeper_hide(D_006A5AB0);
}
