#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Lets the active request change the camera of the player; called once per frame while the request is the first active
 * one in the list. */
void CameraRequest_run(void **arg0) {
    s32 (***temp_v0)(M2C_UNK);

    temp_v0 = playerCamera_findInterface();
    M2C_FIELD(*arg0, void (**)(void **, s32), 0xC)(arg0, (**temp_v0)(temp_v0));
}
