#include "common.h"
#include "m2c_macros.h"

M2C_UNK CatchAction_aimAround();
extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

/* Aims the camera of the scene in which the player is caught, with the common camera around the player. */
void PlayerCaught_aimSuccess(void *arg0, void *arg1) {
    CatchAction_aimAround(arg0, arg1);
}
