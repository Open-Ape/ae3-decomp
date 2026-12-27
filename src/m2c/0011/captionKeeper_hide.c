#include "common.h"
#include "m2c_macros.h"

void CTask_kill(s32);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
extern s32 D_006318A8;

/* Takes the spoken line off the screen; called after a film was played and in every frame by the studio menu. */
void captionKeeper_hide(void) {
    if (!(SHandle_isAlive(D_006318A8) & 0xFF)) {
        return;
    }
    CTask_kill(SHandle_h2p(D_006318A8));
}
