#include "common.h"
#include "game/movies/PlayerCameraBase.h"

/* Resets elapsed time and the water contact flag when this camera becomes current, then calls its start method. */
void PlayerCameraBase_onEnter(PlayerCameraBase *arg0) {
    *(s32 *)&arg0->unknown_3A0 = 0;
    arg0->unknown_421 = 0;
    ((void (**)(PlayerCameraBase *))arg0->vtable)[8](arg0);
}
